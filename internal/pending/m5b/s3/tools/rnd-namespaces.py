# random: tags, hidden friends, ghosts, reals, using-declarations (chains), using-directives. usage: rnd.py count seed [base]
import random,subprocess,os,re,sys,tempfile,collections,concurrent.futures
A='/tmp/claude-1000/s/171675726538/scratchpad/audit-oc2'
F='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-o'
env=dict(os.environ, EDG_BASE=F+'/bases/docker/dev-env/gcc')
n,seed=int(sys.argv[1]),int(sys.argv[2]); b=A+('/bin-base' if len(sys.argv)>3 else '/bin-tip')
CM=['--c++20','--clang_version=210108','--no_defer_parse_function_templates','--instantiate=used']
HEAD='''#ifdef ERASED
#define GHOST(...)
#else
#define GHOST(...) [[edg::r_ghost(__VA_ARGS__)]];
#endif
template <int V> struct Show;
struct Q { };
struct Fn { template <class T> constexpr int operator()(T) const { return 77; } };
'''
SIG=['int','long','double','char *','Q','const FF &']
def ns_body(r,name,k,outer):
    """declarations of h in namespace `name`"""
    out=[]; feats=set(); sigs=SIG[:]; r.shuffle(sigs)
    pr=dict(tag=.3,ghost=.55,friend=.4,real=.3,dir=.35,inl=.15)
    if r.random()<pr['tag']: out.append('struct h { int v; constexpr h() : v(%d) { } template <class T> constexpr h(T) : v(%d) { } constexpr operator int() const { return v; } };'%(k,k)); feats.add('tag')
    if r.random()<pr['ghost']: out.append('GHOST(constexpr int h(%s) { return 90; })'%sigs.pop()); feats.add('ghost')
    if r.random()<pr['ghost']*.3: out.append('GHOST(constexpr int h(%s) { return 91; })'%sigs.pop()); feats.add('ghost')
    if r.random()<pr['friend']: out.append('struct Z%d { friend constexpr int h(%s) { return %d; } };'%(k,sigs.pop(),k+1)); feats.add('friend')
    if r.random()<pr['real']: out.append('constexpr int h(%s) { return %d; }'%(sigs.pop(),k+2)); feats.add('real')
    if outer and r.random()<pr['dir']: out.append('using namespace %s;'%r.choice(outer)); feats.add('dir')
    if outer and r.random()<.4: out.append('using %s::h;'%r.choice(outer)); feats.add('use')
    r.shuffle(out)
    if r.random()<pr['inl'] and out:
        i=r.randrange(len(out)); out[i]='inline namespace I%d { %s }'%(k,out[i])
    return out,feats
def gen(r):
    L=[HEAD]; fs={}
    L.append('namespace A0 { struct FF { constexpr operator long() const { return 1; } %s }; } using A0::FF;'%r.choice(['','friend constexpr int h(const FF &) { return 5; }']))
    g=r.random()
    if g<.4: L.append(r.choice(['inline constexpr Fn h{};','constexpr int h(...) { return 7; }','constexpr int h(double) { return 7; }']))
    names=[]
    for i,nm in enumerate(['P','N','M','O']):
        o,f=ns_body(r,nm,10*(i+1),names); L.append('namespace %s { %s }'%(nm,' '.join(o))); fs[nm]=f; names.append(nm)
    where=r.choice(['M','O','N','O'])
    arg=r.choice(['1','1L','1.0','Q{}','A0::FF{}','(char *)nullptr'])
    use=r.choice(['plain','plain','tmpl','req','qual','qreq','block'])
    if use=='plain': L.append('namespace %s { constexpr int u() { return int(h(%s)); } }'%(where,arg)); e='%s::u()'%where
    elif use=='tmpl': L.append('namespace %s { template <class T> constexpr int u(T t) { return int(h(t)); } }'%where); e='%s::u(%s)'%(where,arg)
    elif use=='req': L.append('namespace %s { template <class T> constexpr int u(T t) { if constexpr (requires { h(t); }) return int(h(t)); else return -1; } }'%where); e='%s::u(%s)'%(where,arg)
    elif use=='qual': e='int(%s::h(%s))'%(where,arg)
    elif use=='qreq': L.append('template <class T> constexpr int u(T t) { if constexpr (requires { %s::h(t); }) return int(%s::h(t)); else return -1; }'%(where,where)); e='u(%s)'%arg
    else: L.append('constexpr int u() { using %s::h; return int(h(%s)); }'%(where,arg)); e='u()'
    L.append('Show<(%s)> s;'%e)
    return '\n'.join(L)+'\n',fs,where,use
def run(cmd):
    with tempfile.TemporaryDirectory() as d:
        p=subprocess.run(cmd,capture_output=True,text=True,cwd=d,env=env,timeout=60); return p.stdout+p.stderr
def one(i):
    r=random.Random(seed*100003+i); s,fs,w,u=gen(r); f=A+'/rnd/%d_%d.cpp'%(seed,i); open(f,'w').write(s)
    def cl(o):
        named='spec-only' in o; v=re.findall(r'Show<\(?(?:int\))?(-?\d+)',o)
        errs=[l for l in o.splitlines() if re.search(r'line \d+: error|: error',l)]
        other=[l for l in errs if 'Show' not in l]
        if re.search('assertion failed at|internal error',o): return 'CRASH'
        return 'named' if named else ('error' if other else (v[0] if v else '?'))
    base=[b+'/cpfe','--no_wrap_diagnostics','--no_code_gen']+CM
    e=cl(run(base+['-DERASED',f])); g=cl(run(base+[f]))
    if g=='CRASH' or e=='CRASH': k='crash'
    elif g=='named': k='named'
    elif g==e: k='same'
    elif e=='error': k='erased error'
    else: k='DIFF'
    return i,k,e,g,fs,w,u,f
os.makedirs(A+'/rnd',exist_ok=True)
c=collections.Counter(); bad=[]
with concurrent.futures.ThreadPoolExecutor(2) as ex:
    for t in ex.map(one,range(n)):
        c[t[1]]+=1
        if t[1] in('DIFF','crash'): bad.append(t)
        elif True: os.unlink(t[7])
print(dict(c))
bad=[t for t in bad if t[3]!="error"]
for t in bad[:60]:
    tf=[k for k,v in t[4].items() if {'tag','friend','ghost'}<=v]
    r=subprocess.run(['clang++-21','-std=c++20','-w','-fsyntax-only','-DERASED',t[7]],capture_output=True,text=True).stderr
    cv=re.findall(r'Show<\(?(?:int\))?(-?\d+)',r); co=[l for l in r.splitlines() if ' error:' in l and 'Show' not in l]
    print(t[1],'erased',t[2],'ghost',t[3],'clang',cv[:1],co[:1] and co[0][-70:],t[5],t[6],'tag+friend+ghost in',tf,os.path.basename(t[7]))
