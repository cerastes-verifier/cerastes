"""savereport.py <agent id> <marker text> <out file>: an agent's hand-back text from its transcript."""
import json, sys
D = '/home/matt/.claude/projects/-home-matt-Documents-cerastes-cerastes--claude-worktrees-m4-7/47037367-7816-43d3-85fa-c9f8696c3982/subagents/'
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
