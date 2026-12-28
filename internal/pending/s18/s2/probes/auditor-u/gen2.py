import sys,random,importlib.util
sys.argv=[sys.argv[0]]+sys.argv[1:]
seed=int(sys.argv[1]); cnt=int(sys.argv[2]); out=sys.argv[3]; nosw=len(sys.argv)>4
src=open('/tmp/claude-1000/s/969051992920/scratchpad/au/gen.py').read().split("open(out,'w')")[0]
src=src.replace("  int z = 0;\n  int *p = NULL;\n  if (u > 9u) {\n    p = &z;\n  }\n","")
for t in ["'p != NULL',","'p == NULL',","'p',","'NULL != p',"]:
    assert t in src; src=src.replace(t,'')
exec(src)
def stm(w=True):
    e=ex(r.choice([1,2,2]),w)
    while 'n->next' not in e: e=ex(2,w)
    f=r.randrange(9)
    if f==0: return 'v = %s;'%e
    if f==1: return 'if (%s) {\n v = 1;\n a = 0;\n}'%e
    if f==2: return 'if (%s)\n v = %s;\nelse if (%s)\n v = 7;'%(atom(),e,ex(1,w))
    if f==3: return '%s ? (void)(v = n->next->value) : (void)(v = %s);'%(atom(),e)
    if f==4: return '{\n int t%d = %s;\n v = t%d;\n}'%((r.randrange(9999),)*1+(e,)+(0,)) if False else '{\n int t = %s;\n v = t;\n}'%e
    if f==5: return 'v = same(%s);'%e
    if f==6: return 'v = 0, v = %s;'%e
    if f==7: return 'do {\n v = %s;\n} while (0);'%e
    if f==8: return 'n->next->value = %s;'%e
def ctx(d):
    if d==0: return stm()
    c=r.randrange(8 if not nosw else 7)
    i=lambda: ctx(d-1)
    if c==0: return '{\n%s\n%s\n}'%(i(),i())
    if c==1: return 'if (%s) {\n%s\n} else {\n%s\n}'%(atom(),i(),i())
    if c==2: return 'do {\n%s\nif (%s) {\nbreak;\n}\n%s\n} while (0);'%(i(),atom(),i())
    if c==3: return 'switch (k) {\ncase 1: {\n%s\nbreak;\n}\ncase 2:\nk = 3;\nbreak;\ndefault: {\n%s\n}\n}'%(i(),i())
    if c==4: return 'i = 0;\nCERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL && n->next != NULL && 0 <= i && i <= 3)\nCERASTES_DECREASES(3 - i)\nwhile (i < 3) {\ni = i + 1;\n%s\nif (b) {\ncontinue;\n}\n%s\n}'%(i(),i())
    if c==5: return 'if (%s) {\n%s\nreturn %s;\n}'%(atom(),i(),ex(1,False))
    if c==6: return stm()
    if c==7: return 'switch (k) {\ncase 1:\n%s\nbreak;\ndefault:\n%s\n}'%(i(),i())
def fn(i):
    return SIG%i+'  int i = 0;\n'+ctx(2)+'\n  return v + (i > 0);\n}\n'
open(out,'w').write(PRE+'\n'.join(fn(i) for i in range(cnt)))
