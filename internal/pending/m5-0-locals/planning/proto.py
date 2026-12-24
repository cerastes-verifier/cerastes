import sys, collections, re, functools
sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/scripts')
sys.dont_write_bytecode=True
import mutate as mu
KW=mu._DECL_KEYWORDS
SPEC_OK={"const","static","register","constexpr"}
WHOLE={"typedef","using","template","class","typename"}
class Unreadable(Exception): pass
DIR=re.compile(r"^[ \t]*#[ \t]*([a-z_]*)[ \t]*([A-Za-z_]\w*)?(\()?(.*)$", re.M)

def file_macros(src):
    """names #defined in the file that may stand for more than a constant"""
    bad=set()
    for m in DIR.finditer(src):
        if m.group(1)=='define':
            rest=m.group(4)
            if m.group(3) or re.search(r"[A-Za-z_]",re.sub(r"\b\d+[uUlL]*\b","",rest.split('//')[0])) or rest.rstrip().endswith('\\'):
                bad.add(m.group(2))
    return bad

class Reader:
    def __init__(s,src,toks,pair,o,c,params,fnames):
        s.t=toks; s.p=pair; s.o=o; s.c=c; s.poison=set(); s.clauses={}; s.fn=fnames
        s.block(o+1,c,dict(params),set())
    def is_(s,i,x): return i<len(s.t) and s.t[i].kind=='op' and s.t[i].text==x
    def idents(s,a,b): return {s.t[k].text for k in range(a,b) if s.t[k].kind=='ident'}
    def pz(s,a,b): s.poison|=s.idents(a,b)-KW
    def block(s,i,end,env,here):
        while i<end: i=s.stmt(i,end,env,here,False)
        if i!=end: raise Unreadable('overrun')
    def semi(s,i,end):
        while i<end:
            t=s.t[i]
            if t.kind=='op':
                if t.text in mu._OPEN: i=s.p[i]+1; continue
                if t.text==';': return i
                if t.text in mu._CLOSE: break
            i+=1
        raise Unreadable('no ;')
    def declare(s,env,here,name,signed):
        if name in here: s.poison.add(name)
        here.add(name); env[name]=signed
    def stmt(s,i,end,env,here,sub):
        t=s.t
        while i<end:
            if s.is_(i,'[') and s.is_(i+1,'['): i=s.p[i]+1; continue
            if t[i].kind=='ident' and t[i].text.startswith('CERASTES_'):
                if s.is_(i+1,'('):
                    c=s.p[i+1]
                    if s.is_(c+1,';'):
                        if t[i].text=='CERASTES_CHECK': s.clauses[t[i+1].end]=dict(env)
                        elif t[i].text=='CERASTES_GHOST' and c>i+2: s.simple(i+2,c,env,here,sub)
                        return c+2
                    i=c+1; continue
                i+=1; continue
            j=mu.skip_labels(t,s.p,i,end)
            if j!=i: i=j; continue
            break
        if i>=end: 
            return i
        x=t[i]
        if x.kind=='op' and x.text=='{':
            s.block(i+1,s.p[i],dict(env),set()); return s.p[i]+1
        if x.kind=='op' and x.text==';': return i+1
        if x.kind=='ident' and x.text in ('if','while','switch','for'):
            j=i+1
            if x.text=='if' and t[j].text=='constexpr': j+=1
            if not s.is_(j,'('): raise Unreadable('head')
            c=s.p[j]; env2=dict(env); here2=set()
            if x.text=='for':
                parts=[];a=k=j+1
                while k<c:
                    if t[k].kind=='op' and t[k].text in mu._OPEN: k=s.p[k]+1; continue
                    if s.is_(k,';'): parts.append((a,k)); a=k+1
                    k+=1
                parts.append((a,c))
                if len(parts)!=3: s.pz(j+1,c)
                else:
                    if parts[0][0]<parts[0][1]: s.simple(*parts[0],env2,here2,False)
                    if mu._is_declaration(t,*parts[1]): s.pz(*parts[1])
            else:
                if mu._is_declaration(t,j+1,c) or any(s.is_(k,';') for k in range(j+1,c)): s.pz(j+1,c)
            i=s.stmt(c+1,end,env2,here2,True)
            if x.text=='if' and i<end and t[i].kind=='ident' and t[i].text=='else':
                i=s.stmt(i+1,end,env2,here2,True)
            return i
        if x.kind=='ident' and x.text=='do':
            i=s.stmt(i+1,end,dict(env),set(),True)
            if not(i<end and t[i].text=='while' and s.is_(i+1,'(') and s.is_(s.p[i+1]+1,';')): raise Unreadable('do')
            return s.p[i+1]+2
        e=s.semi(i,end)
        if x.kind=='ident' and x.text in ('return','break','continue','goto'): return e+1
        if x.kind=='ident' and x.text in ('static_assert','_Static_assert') and s.is_(i+1,'('): return e+1
        if x.kind=='ident' and x.text in ('else','case','default','try','catch','asm','__asm__'): raise Unreadable(x.text)
        if x.kind=='ident' and x.text=='assert' and s.is_(i+1,'(') and s.p[i+1]+1==e:
            s.clauses[t[i+1].end]=dict(env); return e+1
        s.simple(i,e,env,here,sub); return e+1
    def simple(s,i,e,env,here,sub):
        t=s.t
        for k in range(i,e-1):   # a definition of a type inside the statement leaks its names
            if t[k].text in ('enum','struct','union','class') and (s.is_(k+1,'{') or s.is_(k+2,'{') ):
                s.pz(i,e); return
        x=t[i]
        if x.kind in('number','char','string'): return
        if x.kind=='op':
            if x.text in('(','*','++','--','!','~','-','+'): return
            raise Unreadable('op '+x.text)
        if x.text in WHOLE: s.pz(i,e); return
        n=t[i+1] if i+1<e else None
        decl = x.text in KW or (n is not None and (n.kind=='ident' or n.kind=='op' and n.text in('*','&','&&')))
        if decl:
            if sub: s.pz(i,e); return
            s.declaration(i,e,env,here); return
        if n is None: return
        if n.text in('::','<'): s.pz(i,e); return
        if n.text=='(':
            c=s.p[i+1]
            if c+1==e:
                if x.text not in s.fn: s.pz(i+2,c)
            elif t[c+1].text in('.','->'): return
            else: s.pz(i,e)
            return
    def declaration(s,i,e,env,here):
        t=s.t; k=i
        while k<e and t[k].kind=='ident': k+=1
        run=[u.text for u in t[i:k] if not u.text.startswith('CERASTES_')]
        nxt=t[k].text if k<e else None
        def signed(spec): return mu.is_signed_builtin([w for w in spec if w not in SPEC_OK])
        if nxt in('(','<','::') : s.pz(i,e); return
        if nxt in(None,'=',',','{','['):
            if len(run)<2 or run[-1] in KW: 
                raise Unreadable('run')
            spec=run[:-1]; s.poison|=set(spec)-KW
            sg=signed(spec)
            # an initializer may read an outer name of the same spelling only as itself: no matter
            s.declare(env,here,run[-1],sg and nxt!='[')
        elif nxt in('*','&','&&'):
            spec=run; sg=signed(spec); s.poison|=set(spec)-KW
            a=k
            while k<e and not(t[k].kind=='op' and t[k].text in('=',',')): 
                k=s.p[k]+1 if t[k].text in mu._OPEN else k+1
            s.pz(a,k)
        else: raise Unreadable('decl '+nxt)
        while True:
            while k<e and not s.is_(k,','):
                k=s.p[k]+1 if t[k].kind=='op' and t[k].text in mu._OPEN else k+1
            if k>=e: return
            k+=1; a=k
            if k<e and t[k].kind=='ident' and t[k].text not in KW and (k+1>=e or t[k+1].text in('=',',','{')):
                s.declare(env,here,t[k].text,sg); k+=1
            else:
                while k<e and not(t[k].kind=='op' and t[k].text in('=',',')):
                    k=s.p[k]+1 if t[k].text in mu._OPEN else k+1
                s.pz(a,k)

@functools.lru_cache(maxsize=4)
def check_env(src):
    """clause start offset -> frozenset of signed names; reasons for unreadable functions"""
    toks=mu.lex(src); pair=mu.matching(toks); out={}; why=[]
    bodies=mu.function_bodies(toks,pair)
    macros=file_macros(src); fn={toks[k].text for k in mu.declarator_indexes(toks,pair)}
    userassert='assert' in fn or 'assert' in macros or not re.search(r'#\s*include\s*<(assert\.h|cassert)>',src)
    for o,c in bodies:
        u=o-1
        while u>=0 and not(toks[u].kind=='op' and toks[u].text in(';','}','{')): u-=1
        v=next((k for k in range(u+1,o) if toks[k].text=='(' and toks[k-1].kind=='ident'),None)
        if v is None: continue
        a,b=toks[u+1].start,toks[c].end
        name=toks[v-1].text
        dirs=[m.group(1) for m in DIR.finditer(src,a,b) if m.group(1)!='pragma']
        if dirs: why.append((name,'directive in the function')); continue
        used={t.text for t in toks[u+1:c]}
        if used&macros: why.append((name,'macro of the file: '+','.join(sorted(used&macros)))); continue
        sg=next((s for s in mu._function_signatures(src) if s.decl_start==a),None)
        params={t.text:False for t in toks[v+1:pair[v]] if t.kind=='ident' and t.text not in KW}
        params|={n:True for n in (sg.signed_params if sg else ())}
        try: r=Reader(src,toks,pair,o,c,params,fn)
        except (Unreadable,IndexError,KeyError) as err: why.append((name,'unreadable: '+repr(err))); continue
        for off,env in r.clauses.items(): out[off]=frozenset(n for n,g in env.items() if g and n not in r.poison)
    return out,why,userassert

def new_safe(m,src):
    if m.op in mu.EFFECT_OPS: return False
    env,why,ua=check_env(src)
    if m.op=='delete-stmt': return mu.is_assert_statement(src[m.start:m.end]) and not ua
    f=mu.contract_clause(src,m.start) or mu.assert_clause(src,m.start)
    if f is None or f[0] not in('CHECK','ASSERT'): return mu.is_safe_direction(m,src)
    if f[0]=='ASSERT' and ua: return False
    if m.op=='relop' and m.original in('==','!='): return False
    if not(f[1]<=m.start and m.end<=f[2]): return False
    allowed=env.get(f[1],frozenset())
    cl=src[f[1]:f[2]]; mc=src[f[1]:m.start]+m.replacement+src[m.end:f[2]]
    if not mu.clause_is_modelled(cl,allowed) or not mu.clause_is_modelled(mc,allowed): return False
    return mu.clause_relation(cl,mc)=='weaker'
