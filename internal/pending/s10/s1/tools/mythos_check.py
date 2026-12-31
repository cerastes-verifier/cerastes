#!/usr/bin/env python3
"""mythos_check.py <agent-id>: the plan's checks of a security-evaluator's transcript (S10 plan, 3.2 step 2):
every assistant message's model, and any line that says the agent switched. Prints counts; exit 0 only if all are claude-mythos-5-2."""
import json,sys,glob,os,collections
d=os.path.expanduser('~/.claude/projects/-Users-mattborland-Documents-cerastes-git--claude-worktrees-s10')
f=glob.glob(f'{d}/*/subagents/agent-{sys.argv[1]}.jsonl')
assert len(f)==1,f
m=collections.Counter(); sw=0; n=0; peak=0; out=0
seen=set()
for l in open(f[0]):
    n+=1
    o=json.loads(l)
    if o.get('type')=='assistant':
        g=o['message']; m[g.get('model')]+=1
        u=g.get('usage') or {}
        if g.get('id') not in seen:
            seen.add(g.get('id')); out+=u.get('output_tokens',0)
        peak=max(peak,sum(u.get(k,0) or 0 for k in('input_tokens','cache_read_input_tokens','cache_creation_input_tokens')))
        for c in g.get('content',[]):
            if c.get('type')=='text' and 'agent switched to' in c['text'].lower(): sw+=1
    elif 'agent switched to' in json.dumps(o).lower(): sw+=1
ok=set(m)=={'claude-mythos-5-2'}
print('lines',n,'assistant messages by model',dict(m),'lines with "agent switched to":',sw,'peak context',peak,'output tokens',out)
sys.exit(0 if ok and not sw else 1)
