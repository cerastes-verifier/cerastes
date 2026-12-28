import re,sys
# errs.py <src> <txt>: errors by function
src,txt=sys.argv[1:3]
fn=[];cur=None
for l in open(src):
    m=re.match(r'^(?:static )?(?:struct node \*|int|void|bool) ?(\w+)\(',l)
    if m: cur=m.group(1)
    fn.append(cur)
out=[]
for l in open(txt):
    m=re.match(r'(\S+?):(\d+): error: (\S+): (.*)',l)
    if m: out.append((fn[int(m.group(2))-1],int(m.group(2)),m.group(3),m.group(4)[:110]))
for o in out: print(*o)
print(open(txt).read().strip().splitlines()[-1], len(out),'errors')
