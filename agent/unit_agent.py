#!/usr/bin/env python3
"""VeriMod/agent/unit_agent.py NAME TASK_FILE OUT.json --cwd WS [--steps N] [--wall S] -- one unit task with mini-SWE-agent on
an OpenAI-compatible or Gemini endpoint: VERIMOD_API_BASE, VERIMOD_API_KEY, VERIMOD_MODEL (environment). The trajectory (every response
with its usage) goes to OUT.json; the last stdout line is a JSON summary. Options (environment): VERIMOD_API_MODE
(auto|responses|chat, default auto: gpt-* -> /v1/responses, others -> /v1/chat/completions), VERIMOD_OBS_LIMIT (default 40000),
VERIMOD_REASONING reasoning_effort, VERIMOD_NUDGE N (note to start writing after N calls without code), VERIMOD_MAXTOK (default 65536)."""
import argparse, json, os, re, shutil, signal, sys, time, uuid, yaml
from pathlib import Path
# Detach stdin from any interactive PTY so stray commands (e.g. `grep pat $(empty)`) get immediate EOF instead of hanging.
try: os.dup2(os.open(os.devnull, os.O_RDONLY), 0)
except OSError: pass
os.environ.setdefault('LITELLM_LOCAL_MODEL_COST_MAP', 'True')
import litellm
from minisweagent import package_dir
from minisweagent.agents.default import DefaultAgent
from minisweagent.environments.local import LocalEnvironment
from minisweagent.models.litellm_model import LitellmModel
from minisweagent.models.litellm_response_model import BASH_TOOL_RESPONSE_API, LitellmResponseModel


class StreamingLitellmResponseModel(LitellmResponseModel):
    """LitellmResponseModel streaming SSE events and returning response.completed (required by Responses-only endpoints)."""
    @staticmethod
    def _clean_input(messages):
        bad = {'async_', 'caller', 'namespace'}
        return [{k: v for k, v in m.items() if v is not None and k not in bad} if isinstance(m, dict) else m for m in messages]

    def _query(self, messages, **kwargs):
        kw = self.config.model_kwargs | kwargs
        kw['stream'] = True
        evts = litellm.responses(model=self.config.model_name, input=self._clean_input(messages),
                                 tools=[BASH_TOOL_RESPONSE_API], **kw)
        final = None
        for ev in evts:
            t = getattr(ev, 'type', None) or (ev.get('type') if isinstance(ev, dict) else None)
            if t == 'response.completed': final = getattr(ev, 'response', None) or ev.get('response')
            elif t == 'response.failed': raise RuntimeError('Responses API failed: %s' % (getattr(ev, 'response', None) or ev))
        if final is None: raise RuntimeError('Responses API stream ended without response.completed')
        return final


class GuardedLocalEnvironment(LocalEnvironment):
    """Lightweight workspace & network guard used when OS sandbox-exec is unavailable (Linux)."""
    def execute(self, action, cwd='', *, timeout=None):
        cmd = action.get('command', '') if isinstance(action, dict) else str(action)
        if os.environ.get('VERIMOD_SANDBOX', '1') != '0' and shutil.which('sandbox-exec') is None:
            bad = None
            if re.search(r'\b(curl|wget|ssh|scp|nc|git)\b|https?://', cmd, re.I):
                bad = 'network / git commands are forbidden inside the agent sandbox'
            elif re.search(r'\bchmod\b[^\n]*(unitcheck|unittime|check\.sh|build_check|speed\.sh|scripts|gen/|rtl/|docs/|src/|llmcpp|units_io|deps\.json)', cmd):
                bad = 'modifying read-only framework or input files is forbidden'
            elif re.search(r'(?:^|[\s\'"=/])\.\./|/(?:rtl|chipyard|xiangshan|VeriMod|designs)/|\bfind\s+/(?!tmp)', cmd):
                bad = 'accessing files outside the unit workspace is forbidden'
            if bad:
                res = {'output': '[verimod sandbox] BLOCKED: %s. Work only inside this workspace.\n' % bad, 'returncode': 126, 'exception_info': bad}
                self._check_finished(res)
                return res
        return super().execute(action, cwd=cwd, timeout=timeout)


ap = argparse.ArgumentParser(); ap.add_argument('name'); ap.add_argument('task'); ap.add_argument('out'); ap.add_argument('--cwd', required=True)
ap.add_argument('--steps', type=int, default=250); ap.add_argument('--wall', type=int, default=3600)
a = ap.parse_args(); E = os.environ
m_raw = E.get('VERIMOD_MODEL', '')
is_gemini_native = (m_raw.startswith('gemini/') or m_raw.startswith('gemini-')) and not E.get('VERIMOD_API_BASE')
for k in (('VERIMOD_API_KEY', 'VERIMOD_MODEL') if is_gemini_native else ('VERIMOD_API_BASE', 'VERIMOD_API_KEY', 'VERIMOD_MODEL')):
    if not E.get(k): raise SystemExit('%s is not set (see VeriMod/README.md, "Model endpoint")' % k)
cfg = yaml.safe_load((package_dir / 'config' / 'mini.yaml').read_text())
agent_cfg = {k: v for k, v in cfg['agent'].items() if k in ('system_template', 'instance_template')}
t = agent_cfg['instance_template']; i = t.index('## Recommended Workflow'); j = t.index('## Command Execution Rules')
agent_cfg['instance_template'] = t[:i] + (Path(__file__).resolve().parent / 'workflow.md').read_text() + '\n' + t[j:]   # our workflow, not SWE-bench's
L = int(E.get('VERIMOD_OBS_LIMIT', '40000')); H = L // 2
obs_tpl = ('<returncode>{{ output.returncode }}</returncode>\n'
           '{%- if output.exception_info %}\n<exception>{{ output.exception_info }}</exception>{% endif %}\n'
           '{%- if output.output | length < ' + str(L) + ' %}\n<output>\n{{ output.output }}</output>\n'
           '{%- else %}\n<warning>Output too long ({{ output.output | length }} characters): first and last ' + str(H) +
           ' shown. Narrow it with grep or sed -n.</warning>\n<output_head>\n{{ output.output[:' + str(H) + '] }}</output_head>\n'
           '<output_tail>\n{{ output.output[-' + str(H) + ':] }}</output_tail>\n{%- endif %}')
api_mode = E.get('VERIMOD_API_MODE', 'auto').lower()
m_bare = m_raw.split('/', 1)[1] if '/' in m_raw else m_raw
use_responses = (not is_gemini_native) and (api_mode == 'responses' or (api_mode == 'auto' and m_bare.startswith('gpt-')))
req_to = int(E.get('VERIMOD_REQ_TIMEOUT', '300'))
mkw = {'api_key': E['VERIMOD_API_KEY'], 'drop_params': True, 'timeout': req_to, 'num_retries': 3}
if is_gemini_native:
    os.environ['GEMINI_API_KEY'] = E['VERIMOD_API_KEY']
    model_name = m_raw if m_raw.startswith('gemini/') else 'gemini/' + m_raw
else:
    mkw['api_base'] = E['VERIMOD_API_BASE']
    model_name = m_raw if '/' in m_raw else 'openai/' + m_raw
if use_responses:
    if E.get('VERIMOD_REASONING'): mkw['reasoning'] = {'effort': E['VERIMOD_REASONING']}
    if E.get('VERIMOD_CACHE_KEY', '1') != '0': mkw['prompt_cache_key'] = f'verimod-{a.name}-{uuid.uuid4().hex[:12]}'
    model_cls = StreamingLitellmResponseModel
else:
    mkw['max_tokens'] = int(E.get('VERIMOD_MAXTOK', '65536'))
    mkw['stream_timeout'] = req_to
    if E.get('VERIMOD_REASONING'): mkw['reasoning_effort'] = E['VERIMOD_REASONING']
    model_cls = LitellmModel
model = model_cls(model_name=model_name, cost_tracking='ignore_errors', observation_template=obs_tpl,
                  format_error_template=cfg['model']['format_error_template'], model_kwargs=mkw)
env = GuardedLocalEnvironment(cwd=a.cwd, timeout=1500, env=cfg['environment']['env'])
# A watchdog on every model call (2026-12-01): a request whose connection a proxy dropped can block forever (socket in
# CLOSE_WAIT, client timeouts not firing); SIGALRM interrupts it after VERIMOD_REQ_TIMEOUT s and the call is retried on a new
# connection, up to 4 times.
class _Hung(BaseException): pass
def _alarm(*_): raise _Hung()
signal.signal(signal.SIGALRM, _alarm)
_query = model.query
def _guarded_query(*args, **kw):
    T = int(E.get('VERIMOD_REQ_TIMEOUT', '300'))
    for k in range(4):
        signal.alarm(T)
        try: return _query(*args, **kw)
        except _Hung:
            sys.stderr.write('model call hung for %d s, retry %d\n' % (T, k + 1))
        finally: signal.alarm(0)
    raise RuntimeError('model call hung %d times' % 4)
model.query = _guarded_query
class NudgeAgent(DefaultAgent):
    wrote = False; last = 0
    def execute_actions(self, message):
        msgs = super().execute_actions(message); N = int(E.get('VERIMOD_NUDGE', '12'))
        if any(re.search(r'(?:^|[;&|\s])(?:python3?\s+)?(?:\./)?scripts/fill_region3\.py\s+\w+\s+\w+\s+\S', x.get('command') or '')
               for x in message.get('extra', {}).get('actions', [])): self.wrote = True
        if N and not self.wrote and self.n_calls >= N and self.n_calls - self.last >= max(1, N // 2) and msgs:
            self.last = self.n_calls
            note = ('\n<note>You have spent %d commands reading without writing code. Write a clean behavioral first draft now '
                    'from the Scala/Chisel source (using scratch/<Name>_*.txt + scripts/fill_region3.py), run a short check, '
                    'and use scripts/diff_cycle.py / scripts/rtl_query.py to fix any mismatches quickly.</note>' % self.n_calls)
            c = msgs[-1].get('content')
            if isinstance(c, str): msgs[-1]['content'] = c + note
            elif isinstance(c, list): c.append({'type': 'text', 'text': note})
        return msgs
agent = NudgeAgent(model, env, **agent_cfg, step_limit=a.steps, cost_limit=0, wall_time_limit_seconds=a.wall, output_path=Path(a.out))
t0 = time.time()
try: res = agent.run(Path(a.task).read_text())
except Exception as e: res = {'exit_status': type(e).__name__, 'error': str(e)}
print(json.dumps({'name': a.name, 'api': 'responses' if use_responses else 'chat', 'wall_s': round(time.time() - t0, 1), 'exit': res.get('exit_status'), 'calls': agent.n_calls}))
