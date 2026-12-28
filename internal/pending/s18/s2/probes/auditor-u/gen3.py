import sys
seed=sys.argv[1]; CNT=int(sys.argv[2]); OUT=sys.argv[3]
sys.argv=['x',seed,'1','/dev/null','nosw']
src2=open('/tmp/claude-1000/s/969051992920/scratchpad/au/gen2.py').read().split("def fn(i)")[0]
exec(src2)
def S(allow_w=True):
    s=stm(allow_w)
    if 'n->next->value =' in s: s=stm(False)
    if r.random()<0.6: s=s.replace('n->next','c->next')
    return s
def fn(i):
    body='  struct node *c = n;\n  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)\n  while (c->next != NULL) {\n'
    if r.random()<0.6: body+='  if (c->value == k) {\n break;\n }\n'
    if r.random()<0.5: body+='  v = %s;\n'%(('(c->next->value > 0) && (%s)'%atom()) if r.random()<0.5 else '(%s) && (c->next->value > 0)'%atom())
    body+='  c = c->next;\n  }\n'
    for _ in range(r.randrange(1,4)): body+=S()+'\n'
    if r.random()<0.4: body+='if (c->value > 3) {\n v = 5;\n}\n'
    if r.random()<0.4: body+=S()+'\n'
    return SIG%i+body+'  return %s;\n}\n'%(ex(1,False) if r.random()<0.5 else 'v')
open(OUT,"w").write(PRE+"\n".join(fn(i) for i in range(CNT)))
