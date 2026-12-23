import re,sys,collections
E='/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/667/evidence'
lst=[l.split() for l in open(E+'/list_raw.txt')]
AE=[(g,n) for g,n in lst if g in 'ABCDE']
def table(path):
    d={}
    for l in open(path):
        l=l.rstrip('\n')
        m=re.match(r'#define (\w+)(\([^)]*\))?\s?(.*)$',l)
        if m: d[m.group(1)]=(m.group(2),m.group(3))
    return d
for mode,files in (('c23',['empty','suite','ext']),('c++20',['empty','suite','ext'])):
    for f in files:
        t=table(f'{E}/out/e.{mode}.{f}.txt')
        und=[n for g,n in AE if n not in t]
        dfd=[n for g,n in AE if n in t]
        print(mode,f,'defined',len(dfd),'undefined',len(und))
        if f=='ext': print(' defined:',' '.join(dfd)); print(' undefined:',' '.join(und))
