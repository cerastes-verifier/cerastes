import re,sys,collections
sys.path.insert(0,'.')
E='/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/667/evidence'
lst=[l.split() for l in open(E+'/list_raw.txt')]
AE={n:g for g,n in lst if g in 'ABCDE'}
FG=[n for g,n in lst if g in 'FG']
def table(path):
    d={}
    for l in open(path):
        l=l.rstrip('\n')
        m=re.match(r'#define (\w+)(\([^)]*\))?\s?(.*)$',l)
        if m: d[m.group(1)]=(m.group(2),m.group(3))
    return d
ident=re.compile(r'[A-Za-z_]\w*')
def direct(t):
    r={}
    for n,(p,b) in t.items():
        # strip string/char literals crudely
        b2=re.sub(r'"(\\.|[^"\\])*"','""',b)
        hits=[x for x in ident.findall(b2) if x in AE]
        if hits: r[n]=sorted(set(hits))
    return r
def closure(t):
    # macro -> set of listed names reached (through other macros' bodies)
    memo={}
    def go(n,stack):
        if n in memo: return memo[n]
        if n in stack: return set()
        stack=stack|{n}
        p,b=t[n]
        b2=re.sub(r'"(\\.|[^"\\])*"','""',b)
        s=set()
        for x in set(ident.findall(b2)):
            if x in AE: s.add(x)
            if x in t and x!=n:
                s|=go(x,stack)
        memo[n]=s
        return s
    return {n:go(n,frozenset()) for n in t}
if __name__=='__main__':
    for mode in ('c23','c++20'):
        for f in ('suite','ext'):
            t=table(f'{E}/out/e.{mode}.{f}.txt')
            d=direct(t); c=closure(t)
            ct={n:sorted(s) for n,s in c.items() if s}
            print('==',mode,f,'macros',len(t),'direct',len(d),'closure',len(ct))
            with open(f'{E}/taint.{mode}.{f}.txt','w') as o:
                for n in sorted(ct):
                    p,b=t[n]
                    o.write(f"{n}{p or ''}\tdirect={','.join(d.get(n,[])) or '-'}\treach={','.join(ct[n])}\tbody={b[:200]}\n")
