import re,sys
def load(fn):
    t=open(fn).read()
    ents={}
    for block in re.split(r'\n\n',t):
        m=re.match(r'(?:(\S+) )?([a-z][a-z0-9-]*)@([0-9a-f]+)',block)
        if m: ents[(m.group(2),m.group(3))]=block
    return t,ents
def ref(s):
    m=re.search(r'([a-z][a-z0-9-]*)@([0-9a-f]+)',s or ''); return (m.group(1),m.group(2)) if m else None
def field(b,name):
    m=re.search(r'^'+name+r':\s*(.*(?:\n\s{20,}.*)?)',b,re.M); return ' '.join(m.group(1).split()) if m else None
def show(ents,key,d=0):
    b=ents.get(key)
    if b is None or d>40: return "?"
    kind=key[0]
    if kind=='expr-node':
        k=field(b,'kind')
        if k=='enk_operation':
            m=re.search(r'eok_\w+',b); op=m.group(0) if m else '?'
            flags=['cg' for x in ('compiler_generated',) if re.search(x+r':\s*TRUE',b)]
            first=re.search(r'operands:\s*(?:\S+ )?(expr-node)@([0-9a-f]+)',b)
            out=[]; c=(first.group(1),first.group(2)) if first else None
            while c:
                out.append(show(ents,c,d+1))
                n=re.search(r'^next:\s*(?:\S+ )?(expr-node)@([0-9a-f]+)',ents[c],re.M)
                c=(n.group(1),n.group(2)) if n else None
            return f"{op}{flags if flags else ''}({', '.join(out)})"
        if k=='enk_constant': return "const["+show(ents,ref(field(b,'constant')),d+1)+"]"
        if k in ('enk_routine','enk_variable','enk_field'):
            n=k[4:]; m=re.search(n+r':\s*[^\n]*?: (\S+)',b); return f"{n} {m.group(1) if m else '?'}"
        return k
    if kind=='constant':
        k=field(b,'kind'); m=re.search(r'^expr:\s*(.*)',b,re.M); tree=''
        if m and 'expr-node@' in m.group(1): tree=' tree='+show(ents,ref(m.group(1)),d+1)
        elif re.search(r'local_expr_ref:\s*TRUE',b): tree=' local_expr_ref'
        ak=re.search(r'abk_\w+',b)
        return f"{k}{' '+ak.group(0) if ak else ''} : {field(b,'type')}{tree}"
    return kind
def returns(fn,pat):
    t,ents=load(fn)
    for m in re.finditer(r'Intermediate language for memory region \d+ \(function "('+pat+r')"\):',t):
        start=m.end(); nxt=t.find('Intermediate language for memory region',start)
        reg=t[start:nxt if nxt>0 else len(t)]
        st=re.search(r'stmk_return[\s\S]{0,600}?(expr-node)@([0-9a-f]+)',reg)
        print(fn.split('.')[-2],m.group(1), show(ents,(st.group(1),st.group(2))) if st else 'NOSTMT')
if __name__=="__main__":
    returns(sys.argv[1],sys.argv[2])
