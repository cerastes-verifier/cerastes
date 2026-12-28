import re,subprocess,sys,os
W='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library';S=W+'/build/cxx-library/s2'
V=W+'/third_party/vlibc/include/vlibc/';F={os.path.realpath(V+x) for x in('cstdlib','stdlib.h','string.h')}|{os.path.realpath(S+'/audit-w2/include/cerastes.h')}
TOK=re.compile(r'\s+|(?P<raw>(?:u8|[uUL])?R"(?P<d>[^(\s\\)]*)\(.*?\)(?P=d)")|(?P<s>(?:u8|[uUL])?"(?:\\.|[^"\\])*"\w*)|(?P<c>(?:u8|[uUL])?\'(?:\\.|[^\'\\])*\')|(?P<n>\.?\d(?:[eEpP][+-]|\'?[\w.])*)|(?P<i>[A-Za-z_$\x80-\uffff][\w$]*)|(?P<p>\.\.\.|<<=|>>=|<=>|->\*|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|##|.)',re.S)
KW=set('bool _Bool void const int long char unsigned signed short float double struct class enum union typedef extern inline static constexpr namespace template typename using noexcept decltype sizeof __typeof__ typeof __extension__ _Static_assert static_assert requires return if else for while restrict __restrict volatile register auto'.split())
def stream(txt):
    out=[];mark=[] # (text,kind,file,line,entrystack)
    f='';ln=1;stack=[];buf=[]
    lines=txt.split('\n');i=0;chunk=[]
    def flush():
        if not chunk:return
        s='\n'.join(chunk)
        n=cl
        for m in TOK.finditer(s):
            k=m.lastgroup
            if k=='d':k='raw'
            if k: out.append((m.group(0),k,f,n,tuple(stack)))
            n+=m.group(0).count('\n')
        chunk.clear()
    cl=1
    for L in lines:
        m=re.match(r'#\s*(?:line )?(\d+) "((?:[^"\\]|\\.)*)"',L)
        if m:
            flush();n=int(m[1]);g=m[2]
            if not stack:stack=[g]
            elif g!=stack[-1]:
                if g in stack:
                    while stack[-1]!=g:stack.pop()
                else:stack.append(g)
            f=g;ln=n;continue
        if re.match(r'\s*#',L):
            flush();out.append((re.sub(r'\s+',' ',L.strip()),'dir',f,ln,tuple(stack)));ln+=1;continue
        if not chunk:cl=ln
        chunk.append(L);ln+=1
    flush();return out
rp={}
def real(f):
    if f not in rp:rp[f]=os.path.realpath(f)
    return rp[f]
def isF(t):
    st=t[4]
    if real(t[2]) in F:return True
    for a,b in zip(st,st[1:]):
        if os.path.basename(b)=='stddef.h' and real(a) in F:return True
    return False
def scan(ts):
    """for each token: (open non-extern brackets by non-F, F-relative depth, declares-name)"""
    res=[];st=[]
    for i,t in enumerate(ts):
        x=t[0];fl=isF(t);decl=False
        if t[1]=='p' and x in '([{':
            ext=x=='{' and i>=2 and ts[i-1][0].startswith('"C') and ts[i-2][0]=='extern'
            res.append((len([1 for e,q in st if not e and not q]),0,False));st.append((ext,fl));continue
        if t[1]=='p' and x in ')]}':
            if st:st.pop()
            res.append((len([1 for e,q in st if not e and not q]),0,False));continue
        real_=[q for e,q in st if not e]
        if t[1]=='i' and x not in KW:
            nx=ts[i+1][0] if i+1<len(ts) else '';pv=ts[i-1][0] if i else ''
            if not real_:
                decl= True if fl else (nx=='(' or nx==';') and pv not in('::','.','->')
            elif len(real_)==1 and nx==')' and (pv=='(' or (pv=='*' and ts[i-2][0]=='(')): # ( name )
                decl= fl
        res.append((len([q for q in real_ if not q]),len(real_),decl))
    return res
def judge(path,opts=()):
    R={}
    for k in'EB':
        p=subprocess.run([S+'/counsel-2/rd.sh',k,path,*opts],capture_output=True,text=True,errors='surrogateescape')
        if p.returncode:return 'REFUSED pp-%s rc%d %s'%(k,p.returncode,(p.stderr.strip().split('\n')or[''])[0][-140:])
        R[k]=stream(p.stdout);R['f'+k]={real(x) for x in re.findall(r'^# \d+ "([^"]*)"',p.stdout,re.M)}
    E,B=R['E'],R['B'];sE,sB=scan(E),scan(B)
    if not any(real(t[2]) in F and os.path.dirname(real(t[2]))+'/'==os.path.realpath(V)+'/' for t in E):return 'accepted (no shim)'
    e=[i for i,t in enumerate(E) if not isF(t)];b=[i for i,t in enumerate(B) if not isF(t)]
    for i,j in zip(e,b):
        if E[i][0]!=B[j][0] or real(E[i][2])!=real(B[j][2]):return 'REFUSED A: %s:%d %r vs %r'%(os.path.basename(E[i][2]),E[i][3],E[i][0],B[j][0])
    if len(e)!=len(b):return 'REFUSED A: length'
    for n,T,s in(('E',E,sE),('B',B,sB)):
        last=None
        for i,t in enumerate(T):
            if isF(t):
                if s[i][0]:return 'REFUSED P(%s): F inside a bracket of the program, after %r'%(n,last)
                if last and not(last[1]=='dir' or last[0] in(';','}','{')):return 'REFUSED P(%s): F after %s:%d %r'%(n,last[2],last[3],last[0])
            else:last=t
    rE={real(t[4][j]) for t in E for j in range(len(t[4]))}|R['fE'];
    for f in R['fB']:
        if f not in R['fE']:return 'REFUSED unread file '+f
    def per(T):
        d={}
        for t in T:
            if isF(t):d.setdefault(real(t[2]),[]).append(t[0])
        return d
    pe,pb=per(E),per(B)
    for f in pb:
        if pb[f]!=pe.get(f):return 'REFUSED F-text differs in '+f
    sysn=set();N=set()
    for i,t in enumerate(E):
        if t[1]!='i':continue
        if isF(t):
            if re.match(r'cerastes|vlibc_|__vlibc_',t[0]) or (sE[i][2] and t[0] not in sysn):N.add(t[0])
        elif sE[i][2] and re.match('/usr/',t[2]):sysn.add(t[0])
    # B: walk
    have=set();i=0
    grp=set()
    k=0
    while k<len(B):  # skip [[cerastes::...]]
        if B[k][0]=='[' and k+3<len(B) and [x[0] for x in B[k:k+4]]==['[','[','cerastes','::']:
            d=0;q=k
            while q<len(B):
                d+=B[q][0] in'([{' and B[q][1]=='p';d-=B[q][0] in')]}' and B[q][1]=='p';grp.add(q);q+=1
                if d==0:break
            k=q
        else:k+=1
    for i,t in enumerate(B):
        if t[1]!='i' or t[0] not in N or i in grp:continue
        if isF(t):have.add(t[0]);continue
        if t[0] in have:continue
        if sB[i][2] and re.match('/usr/',t[2]):have.add(t[0]);continue
        return 'REFUSED B: %s:%d %s'%(os.path.basename(t[2]),t[3],t[0])
    return 'accepted  N2=%s'%sorted(x for x in N if not re.match(r'cerastes|vlibc_|__vlibc_',x))
if __name__=='__main__':
    o=[a for a in sys.argv[1:] if a.startswith('-')]
    for a in sys.argv[1:]:
        if not a.startswith('-'):print('%-34s %s'%('/'.join(a.split('/')[-2:]),judge(a,o)),flush=True)
