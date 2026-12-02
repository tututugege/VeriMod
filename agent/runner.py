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
if SANDBOX:
    sb = rd / 'sandbox.sb'; sb.write_text(subprocess.run([py, str(A / 'sandbox.py'), str(ws), str(rd), prefix, str(dumps)], capture_output=True, text=True, check=True).stdout)
else: print('warning: no sandbox-exec (or VERIMOD_SANDBOX=0): agents run without a sandbox', file=sys.stderr)
tasks = json.load(open(rd / 'tasks.json'))
done = {json.loads(l)['name'] for l in open(rd / 'results.jsonl')} if (rd / 'results.jsonl').exists() else set()
lock = threading.Lock()
def log(m):
    with lock, open(rd / 'progress.txt', 'a') as f: f.write(time.strftime('%H:%M:%S ') + m + '\n')
def agent(name, text, wall):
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
def work():
    while True:
        try: t = q.get_nowait()
        except queue.Empty: return
        log('start ' + t['name']); t0 = time.time()
        a1 = agent(t['name'], t['text'], 3600); ok, out = check(t); rec = {'name': t['name'], 'types': t['types'], 'agent1': a1, 'check1_ok': ok}
        if not ok:
            log('fix   ' + t['name'])
            rec['agent2'] = agent(t['name'] + '_fix', t['text'] + '\n\nAn earlier attempt left your files in place, but the independent check fails:\n' + out[-3500:] +
                                  '\nFix the models (do not start over unless needed) and rerun the checks until every one reports 0 failing.', 1800)
            ok, out = check(t)
        rec.update(ok=ok, total_s=round(time.time() - t0), check_out=out[-2000:])
        with lock, open(rd / 'results.jsonl', 'a') as f: f.write(json.dumps(rec) + '\n')
        log('end   %s ok=%s %ds' % (t['name'], ok, rec['total_s']))
q = queue.Queue()
for t in sorted([t for t in tasks if t['name'] not in done], key=lambda t: -t['rtl_lines']): q.put(t)
log('run %s: %d tasks, %d workers' % (os.environ.get('VERIMOD_MODEL'), q.qsize(), N)); (rd / 'start.txt').write_text(str(int(time.time())))
th = [threading.Thread(target=work) for _ in range(N)]
for x in th: x.start()
for x in th: x.join()
(rd / 'end.txt').write_text(str(int(time.time()))); log('all done')
