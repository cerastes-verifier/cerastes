import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
t=(S/'v3-wt/scripts/testdata/predicates/deep_loop_d2.vpr').read_text(); ls=t.split('\n'); src,decls,_a,_b=NEW.masked_source(t)
lps=[(l.open,l.close) for d in decls if d.kind=='method' and d.has_body for l in NEW.viper_loops(src,d)]; print('loops',lps)
rows=[json.loads(l) for l in open(S/'audit-r2/mut/m5.jsonl') if l.endswith('\n')]
print(collections.Counter((r['v'],'in loop' if any(o<r['at']+1<=c for o,c in lps) else 'outside','run ok' if not r['run'] else 'run refused','alone ok' if not r['alone'] else 'alone refused') for r in rows if r['f']=='deep_loop_d2.vpr'))
for r in rows:
    if r['f']=='deep_loop_d2.vpr' and not r['alone'] and any(o<r['at']+1<=c for o,c in lps): print(r['v'],r['at'],'|',ls[r['at']-3].strip()[:60],'|',ls[r['at']-2].strip()[:60],'|',ls[r['at']-1].strip()[:50])
# a chain from a holder at every place of a loop: hold_once has none, so the switch fixture's holder chain is put into chain_loop's loop with the holder's name of that method
t,mt=read(S/'v3-wt/scripts/testdata/predicates/chain_loop.vpr'); 
