import json,sys
"""save-handback.py <agent id> <marker in the report's first lines> <out file> <title>: the longest string of the agent's transcript that holds the marker."""
aid,mark,out,title=sys.argv[1:5]
p=f'/tmp/claude-1000/-home-matt-Documents-cerastes-cerastes--claude-worktrees-cxx-library/92409359-06b3-42cd-8847-87b0d5f956c9/tasks/{aid}.output'
best=''
def walk(o):
    global best
    if isinstance(o,str):
        if mark in o and len(o)>len(best) and not o.lstrip().startswith('{'): best=o
    elif isinstance(o,dict):
        for v in o.values(): walk(v)
    elif isinstance(o,list):
        for v in o: walk(v)
for l in open(p,encoding='utf-8'):
    try: walk(json.loads(l))
    except Exception: pass
open(out,'w',encoding='utf-8').write(f'# {title} (saved by the orchestrator from the hand-back)\n\n{best}\n'); print(out,len(best))
