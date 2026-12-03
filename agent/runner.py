#!/usr/bin/env python3
"""VeriMod/agent/runner.py WS RUN_DIR DUMPS [WORKERS] -- every task of RUN_DIR/tasks.json: one sealed agent (sandbox.py) per
unit, largest first, WORKERS in parallel; after each agent an independent check (the task's checks, run here, outside
the sandbox); on failure one fix round with the failing output. -> RUN_DIR/results.jsonl, progress.txt. Resumes:
units already in results.jsonl are skipped."""
import json, os, queue, subprocess, sys, threading, time
from pathlib import Path
A = Path(__file__).resolve().parent
ws, rd, dumps = (Path(x).resolve() for x in sys.argv[1:4]); N = int(sys.argv[4]) if len(sys.argv) > 4 else 10
py = sys.executable; prefix = sys.prefix
import shutil
SANDBOX = shutil.which('sandbox-exec') is not None and os.environ.get('VERIMOD_SANDBOX', '1') != '0'   # macOS; elsewhere: unsandboxed
BACKEND = os.environ.get('VERIMOD_BACKEND', 'miniswe').lower()
CODEX_BIN = os.environ.get('VERIMOD_CODEX_BIN') or shutil.which('codex') or str(Path.home() / '.local/bin/codex')
CODEX_PROFILES = [x.strip() for x in os.environ.get('VERIMOD_CODEX_PROFILES', 'default').split(',') if x.strip()]
CODEX_FALLBACK = os.environ.get('VERIMOD_CODEX_FALLBACK', next((p for p in CODEX_PROFILES if p != 'default'), ''))
CODEX_NO_PROXY = set(x.strip() for x in os.environ.get('VERIMOD_CODEX_NO_PROXY_PROFILES', '').split(',') if x.strip())
if SANDBOX and BACKEND != 'codex':
    sb = rd / 'sandbox.sb'; sb.write_text(subprocess.run([py, str(A / 'sandbox.py'), str(ws), str(rd), prefix, str(dumps)], capture_output=True, text=True, check=True).stdout)
elif BACKEND != 'codex': print('warning: no sandbox-exec (or VERIMOD_SANDBOX=0): agents run without a sandbox', file=sys.stderr)
tasks = json.load(open(rd / 'tasks.json'))
done = {json.loads(l)['name'] for l in open(rd / 'results.jsonl')} if (rd / 'results.jsonl').exists() else set()
lock = threading.Lock()
def log(m):
    with lock, open(rd / 'progress.txt', 'a') as f: f.write(time.strftime('%H:%M:%S ') + m + '\n')
def _codex_agent(name, text, wall, profile):
    tf = rd / (name + '.task.txt'); tf.write_text(text); t0 = time.time()
    evp = rd / (name + '.events.jsonl'); errp = rd / (name + '.stderr.log'); lastp = rd / (name + '.last.txt')
    aenv = dict(os.environ)
    if profile in CODEX_NO_PROXY or os.environ.get('VERIMOD_NO_PROXY') == '1':
        for k in ('HTTPS_PROXY', 'HTTP_PROXY', 'https_proxy', 'http_proxy', 'ALL_PROXY', 'all_proxy'): aenv.pop(k, None)
    cmd = [CODEX_BIN, 'exec', '-C', str(ws), '-s', os.environ.get('VERIMOD_CODEX_SANDBOX', 'danger-full-access'),
           '--skip-git-repo-check', '--ephemeral', '--json', '-o', str(lastp)]
    if profile and profile != 'default': cmd += ['-p', profile]
    cmd.append('-')
    try:
        with open(evp, 'w') as fev, open(errp, 'w') as ferr:
            r = subprocess.run(cmd, input=text, stdout=fev, stderr=ferr, text=True, timeout=wall, env=aenv)
        cmds = patches = inp = cached = out_tok = 0
        for l in evp.read_text(errors='replace').splitlines():
            try: e = json.loads(l)
            except Exception: continue
            if e.get('type') == 'item.completed':
                it = e.get('item', {})
                if it.get('type') == 'command_execution': cmds += 1
                elif it.get('type') == 'file_change': patches += 1
            elif e.get('type') == 'turn.completed':
                u = e.get('usage') or {}
                inp += u.get('input_tokens', 0) or 0
                cached += u.get('cached_input_tokens', 0) or 0
                out_tok += u.get('output_tokens', 0) or 0
        info = {'name': name, 'api': 'codex', 'profile': profile, 'calls': cmds + patches, 'cmds': cmds, 'patches': patches,
                'in': inp, 'cached': cached, 'out': out_tok, 'exit': 'Submitted' if r.returncode == 0 else f'rc={r.returncode}'}
    except subprocess.TimeoutExpired:
        info = {'name': name, 'api': 'codex', 'profile': profile, 'exit': f'killed after {wall} s (hung)'}
    info['wall_s'] = round(time.time() - t0); return info
def agent(name, text, wall, profile='default'):
    if BACKEND == 'codex': return _codex_agent(name, text, wall, profile)
    tf = rd / (name + '.task.txt'); tf.write_text(text); t0 = time.time()
    aenv = dict(os.environ)
    if os.environ.get('VERIMOD_NO_PROXY') == '1':   # agents connect to the endpoint directly (proxies that drop long requests)
        for k in ('HTTPS_PROXY', 'HTTP_PROXY', 'https_proxy', 'http_proxy', 'ALL_PROXY', 'all_proxy'): aenv.pop(k, None)
    try:   # a hard limit on the whole agent process: a request hung on a dead connection must not stall the run (2026-12-01)
        r = subprocess.run((['sandbox-exec', '-f', str(sb)] if SANDBOX else []) + [py, str(A / 'unit_agent.py'), name, str(tf), str(rd / (name + '.json')), '--wall', str(wall), '--cwd', str(ws)],
                           capture_output=True, text=True, timeout=wall + 600, env=aenv)
        try: info = json.loads((r.stdout.strip().splitlines() or ['{}'])[-1])
        except Exception: info = {'exit': 'crash', 'tail': (r.stdout + r.stderr)[-500:]}
    except subprocess.TimeoutExpired: info = {'exit': 'killed after %d s (hung)' % (wall + 600)}
    info['wall_s'] = round(time.time() - t0); return info
def check(t):
    outs, ok = [], True
    for c in t['checks']:
        r = subprocess.run(['bash', '-c', c], cwd=ws, capture_output=True, text=True, timeout=3600)
        outs.append('$ ' + c + '\n' + '\n'.join((r.stdout + r.stderr).strip().splitlines()[-8:]))
        last = (r.stdout.strip().splitlines() or [''])[-1]
        if 'BUILD FAIL' in r.stdout + r.stderr or ' 0 failing' not in last: ok = False
    return ok, '\n'.join(outs)
def work(wid):
    prof = CODEX_PROFILES[wid % len(CODEX_PROFILES)] if BACKEND == 'codex' else 'default'
    while True:
        try: t = q.get_nowait()
        except queue.Empty: return
        tag = f' [{prof}]' if BACKEND == 'codex' else ''
        log('start ' + t['name'] + tag); t0 = time.time()
        a1 = agent(t['name'], t['text'], 3600, prof); ok, out = check(t); rec = {'name': t['name'], 'types': t['types'], 'agent1': a1, 'check1_ok': ok}
        if not ok:
            fprof = CODEX_FALLBACK if (BACKEND == 'codex' and prof == 'default' and CODEX_FALLBACK and a1.get('exit') != 'Submitted') else prof
            log('fix   ' + t['name'] + (f' [{fprof}]' if BACKEND == 'codex' else ''))
            rec['agent2'] = agent(t['name'] + '_fix', t['text'] + '\n\nAn earlier attempt left your files in place, but the independent check fails:\n' + out[-3500:] +
                                  '\nFix the models (do not start over unless needed) and rerun the checks until every one reports 0 failing.', 1800, fprof)
            ok, out = check(t)
        rec.update(ok=ok, total_s=round(time.time() - t0), check_out=out[-2000:])
        with lock, open(rd / 'results.jsonl', 'a') as f: f.write(json.dumps(rec) + '\n')
        log('end   %s ok=%s %ds%s' % (t['name'], ok, rec['total_s'], tag))
q = queue.Queue()
for t in sorted([t for t in tasks if t['name'] not in done], key=lambda t: -t['rtl_lines']): q.put(t)
label = ('codex(' + ','.join(CODEX_PROFILES) + ')') if BACKEND == 'codex' else str(os.environ.get('VERIMOD_MODEL'))
log('run %s: %d tasks, %d workers' % (label, q.qsize(), N)); (rd / 'start.txt').write_text(str(int(time.time())))
th = [threading.Thread(target=work, args=(i,)) for i in range(N)]
for x in th: x.start()
for x in th: x.join()
(rd / 'end.txt').write_text(str(int(time.time()))); log('all done')
