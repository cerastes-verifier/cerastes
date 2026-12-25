"""savereport.py <agent id> <marker text> <out file>: an agent's hand-back text from its transcript."""
import json, sys
D = '/home/matt/.claude/projects/-home-matt-Documents-cerastes-cerastes--claude-worktrees-m4-7/af5150f9-52fb-4d3e-b084-062102c7ff45/subagents/'
best = ''
def walk(x):
    global best
    if isinstance(x, str):
        if sys.argv[2] in x and len(x) > len(best): best = x
    elif isinstance(x, dict):
        for v in x.values(): walk(v)
    elif isinstance(x, list):
        for v in x: walk(v)
for l in open(D + f'agent-{sys.argv[1]}.jsonl'):
    try: d = json.loads(l)
    except Exception: continue
    if d.get('type') == 'assistant': walk(d.get('message', {}).get('content'))
open(sys.argv[3], 'w').write(best + '\n'); print(len(best))
