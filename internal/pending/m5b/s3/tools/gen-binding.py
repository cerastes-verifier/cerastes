import os,subprocess,sys,re,itertools,concurrent.futures as cf
A='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s3/o2'
F='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-o'
env=dict(os.environ,EDG_BASE=F+'/bases/docker/dev-env/gcc')
PRE='''#ifdef ERASED
#define GHOST(...)
#else
#define GHOST(...) [[edg::r_ghost(__VA_ARGS__)]];
#endif
struct Q {}; struct D { constexpr operator double() const { return 1.0; } };
template <bool B> struct Bo { static constexpr bool value = B; }; template <int N> struct In { static constexpr int v = N; };
'''
CFG={
 'c1':('constexpr int h(long *) { return 1; } GHOST(int h(Q q) { return 9; })','constexpr int h(double) { return 2; }'),
 'c2':('GHOST(int h(Q q) { return 9; }) constexpr int h(long *) { return 1; }','constexpr int h(double) { return 2; }'),
 'c3':('namespace N1 { constexpr int h(long *) { return 1; } } namespace N2 { GHOST(int h(Q q) { return 9; }) } using namespace N1; using namespace N2;','namespace N1 { constexpr int h(double) { return 2; } }'),
 'c4':('namespace N1 { constexpr int h(long *) { return 1; } GHOST(int h(Q q) { return 9; }) } using N1::h;','namespace N1 { constexpr int h(double) { return 2; } }'),
 'c5':('constexpr int h(long) { return 1; } GHOST(int h(double q) { return 9; })',''),
 'c6':('template <class X> constexpr int h(X *) { return 1; } GHOST(int h(Q q) { return 9; })','constexpr int h(double) { return 2; }'),
 'c7':('constexpr int h(long *) { return 1; } constexpr int h(char *) { return 3; } GHOST(int h(Q q) { return 9; })',''),
 'c8':('constexpr int h(long) { return 1; } GHOST(int h(int q) { return 9; })','constexpr int h(double) { return 2; }'),
 'c9':('constexpr int h(long *) { return 1; }','GHOST(int h(double q) { return 9; })'),
 'ca':('constexpr int h(long) { return 1; } constexpr int h(char *) { return 3; }','GHOST(int h(double q) { return 9; })'),
 'cb':('constexpr int h(long *) { return 1; }','GHOST(int h(Q q) { return 9; }) constexpr int h(double) { return 2; }'),
 'cc':('extern "C" { constexpr int h(long *) { return 1; } } GHOST(int h(Q q) { return 9; })','constexpr int h(double) { return 2; }'),
}
# positions: template defs using $C = h(ARG) call text; and the probe
def pos(H):
  c=lambda a:'%s(%s)'%(H,a)
  return {
 'req_body':('template <class T> constexpr int f(T t) { return requires { %s; } ? 1 : 0; }'%c('t'),'f(1.0)'),
 'ifc':('template <class T> constexpr int f(T t) { if constexpr (requires { %s; }) return %s; else return -1; }'%(c('t'),c('t')),'f(1.0)'),
 'trail':('template <class T> constexpr auto f(T t, int) -> decltype(%s) { return 5; } template <class T> constexpr int f(T, long) { return -1; }'%c('t'),'f(1.0, 0)'),
 'reqcl':('template <class T> requires (requires(T t) { %s; }) constexpr int f(T, int) { return 5; } template <class T> constexpr int f(T, long) { return -1; }'%c('t'),'f(1.0, 0)'),
 'reqcl_val':('template <class T> requires (%s == 1) constexpr int f(T, int) { return 5; } template <class T> constexpr int f(T, long) { return -1; }'%c('T()'),'f(1.0, 0)'),
 'trailreq':('template <class T> constexpr int f(T t, int) requires requires { %s; } { return 5; } template <class T> constexpr int f(T, long) { return -1; }'%c('t'),'f(1.0, 0)'),
 'memreq':('template <class T> struct X { constexpr int m(int) const requires requires(T t) { %s; } { return 5; } constexpr int m(long) const { return -1; } };'%c('t'),'X<double>().m(0)'),
 'friendreq':('template <class T> struct X { friend constexpr int m(X, int) requires requires(T t) { %s; } { return 5; } friend constexpr int m(X, long) { return -1; } };'%c('t'),'m(X<double>(), 0)'),
 'concept':('template <class T> concept C = requires(T t) { %s; };'%c('t'),'C<double>'),
 'concept_cmp':('template <class T> concept I = requires { typename In<sizeof(T)>; }; template <class T> concept C = requires(T t) { { %s } -> I; };'%c('t'),'C<double>'),
 'concept_nested':('template <class T> concept C = requires(T t) { requires %s == 1; };'%c('T()'),'C<double>'),
 'constrained_auto':('template <class T> concept C = requires(T t) { %s; }; constexpr int f(C auto, int) { return 5; } constexpr int f(auto, long) { return -1; }'%c('t'),'f(1.0, 0)'),
 'noexc':('template <class T> void f(T t) noexcept(requires { %s; }) {}'%c('t'),'noexcept(f(1.0))'),
 'deftarg':('template <class T, int V = requires(T t) { %s; }> constexpr int f(T) { return V; }'%c('t'),'f(1.0)'),
 'deftarg_c':('template <class T, class = decltype(%s)> constexpr int f(T, int) { return 5; } template <class T> constexpr int f(T, long) { return -1; }'%c('T()'),'f(1.0, 0)'),
 'nttype':('template <class T, decltype(%s) V = 3> constexpr int f(T, int) { return V; } template <class T> constexpr int f(T, long) { return -1; }'%c('T()'),'f(1.0, 0)'),
 'alias':('template <class T> using Al = decltype(%s); template <class T> constexpr Al<T> f(T, int) { return 5; } template <class T> constexpr int f(T, long) { return -1; }'%c('T()'),'f(1.0, 0)'),
 'alias_v':('template <class T> using Al = Bo<requires(T t) { %s; }>;'%c('t'),'Al<double>::value'),
 'vart':('template <class T> constexpr bool V = requires(T t) { %s; };'%c('t'),'V<double>'),
 'pspec':('template <class T, bool B = true> struct Z { static constexpr int k = -1; }; template <class T> struct Z<T, requires(T t) { %s; }> { static constexpr int k = 5; };'%c('t'),'Z<double>::k'),
 'pspec_t':('template <class T, class = int> struct Z { static constexpr int k = -1; }; template <class T> struct Z<T, decltype(%s)> { static constexpr int k = 5; };'%c('T()'),'Z<double>::k'),
 'pspec_req':('template <class T> struct Z { static constexpr int k = -1; }; template <class T> requires requires(T t) { %s; } struct Z<T> { static constexpr int k = 5; };'%c('t'),'Z<double>::k'),
 'vart_ps':('template <class T, class = int> constexpr int V = -1; template <class T> constexpr int V<T, decltype(%s)> = 5;'%c('T()'),'V<double>'),
 'statmem':('template <class T> struct X { static constexpr bool s = requires(T t) { %s; }; };'%c('t'),'X<double>::s'),
 'outmem':('template <class T> struct X { static const bool s; }; template <class T> constexpr bool X<T>::s = requires(T t) { %s; };'%c('t'),'X<double>::s'),
 'dmi':('template <class T> struct X { bool s = requires(T t) { %s; }; };'%c('t'),'X<double>().s'),
 'enumr':('template <class T> struct X { enum { E = requires(T t) { %s; } }; };'%c('t'),'int(X<double>::E)'),
 'bitf':('template <class T> struct X { unsigned b : 1 + requires(T t) { %s; }; constexpr X() : b(3) {} };'%c('t'),'int(X<double>().b)'),
 'arrb':('template <class T> struct X { char a[1 + requires(T t) { %s; }]; };'%c('t'),'int(sizeof(X<double>))'),
 'aligns':('template <class T> struct alignas(requires(T t) { %s; } ? 16 : 8) X { };'%c('t'),'int(alignof(X<double>))'),
 'base':('template <class T> struct X : Bo<requires(T t) { %s; }> { };'%c('t'),'X<double>::value'),
 'explicitb':('template <class T> struct X { explicit(requires(T t) { %s; }) constexpr X(T) {} }; template <class T> constexpr bool conv(...) { return false; } template <class T> constexpr bool conv(X<T>) { return true; }'%c('t'),'requires(X<double> (*p)(X<double>)) { p({1.0}); }'),
 'glam':('constexpr auto L = [](auto t) { return requires { %s; }; };'%c('t'),'L(1.0)'),
 'glam_tr':('constexpr auto L = [](auto t) -> decltype(%s) { return 5; }; template <class F> constexpr int cl(F f, int) requires requires { f(1.0); } { return 5; } template <class F> constexpr int cl(F, long) { return -1; }'%c('t'),'cl(L, 0)'),
 'glam_req':('constexpr auto L = [](auto t) requires requires { %s; } { return 5; }; template <class F> constexpr int cl(F f, int) requires requires { f(1.0); } { return 5; } template <class F> constexpr int cl(F, long) { return -1; }'%c('t'),'cl(L, 0)'),
 'glam_head':('constexpr auto L = []<class T, int V = requires(T t) { %s; }>(T) { return V; };'%c('t'),'L(1.0)'),
 'glam_noex':('constexpr auto L = [](auto t) noexcept(requires { %s; }) { return 5; };'%c('t'),'noexcept(L(1.0))'),
 'glam_def':('constexpr auto L = []<class T>(T t, bool b = requires { %s; }) { return b; };'%c('T()'),'L(1.0)'),
 'glam_in_fn':('constexpr int f() { auto L = [](auto t) { return requires { %s; }; }; return L(1.0); }'%c('t'),None),
 'glam_nested':('constexpr auto L = [](auto t) { return [=](auto u) { return requires { %s; }; }; };'%c('u'),'L(1)(1.0)'),
 'guide':('template <class T, bool B> struct W { constexpr W(T) {} static constexpr bool b = B; }; template <class T> W(T) -> W<T, requires(T t) { %s; }>;'%c('t'),'decltype(W(1.0))::b'),
 'fold':('template <class... T> constexpr int f(T... t) { return (requires { %s; } + ...); }'%c('t'),'f(1.0, 2.0)'),
 'pack':('template <class... T> constexpr int f(T... t) { return requires { %s; }; }'%c('t...'),'f(1.0)'),
 'body':('template <class T> constexpr int f(T t) { return %s; }'%c('t'),'f(1.0)'),
 'body_conv':('template <class T> constexpr int f(T t) { return %s; }'%c('t'),'f(D())'),
 'defarg':('template <class T> constexpr int f(T t, bool b = requires { %s; }) { return b; }'%c('T()'),'f(1.0)'),
 'defarg_mem':('template <class T> struct X { constexpr int m(bool b = requires(T t) { %s; }) const { return b; } };'%c('t'),'X<double>().m()'),
 'memtmpl':('struct X { template <class T> constexpr int m(T t) const { return requires { %s; }; } };'%c('t'),'X().m(1.0)'),
 'memtmpl_out':('struct X { template <class T> constexpr auto m(T t) const -> decltype(%s); constexpr int m(...) const { return -1; } }; template <class T> constexpr auto X::m(T t) const -> decltype(%s) { return 5; }'%(c('t'),c('t')),'X().m(1.0)'),
 'redecl':('template <class T> constexpr auto f(T t, int) -> decltype(%s); template <class T> constexpr int f(T, long) { return -1; } template <class T> constexpr auto f(T t, int) -> decltype(%s) { return 5; }'%(c('t'),c('t')),'f(1.0, 0)'),
 'local_cls':('template <class T> constexpr int f(T t) { struct Y { bool b = requires(T u) { %s; }; }; return Y().b; }'%c('u'),'f(1.0)'),
 'ptmf':('template <class T> struct X { template <class U> static constexpr int m(U u) { return requires { %s; }; } };'%c('u'),'X<int>::m(1.0)'),
 'ttp':('template <class T, template <bool> class B = Bo> constexpr int f(T t) { return B<requires { %s; }>::value; }'%c('t'),'f(1.0)'),
 'nontmpl_ok':('constexpr int f() { return requires { %s; }; }'%c('(long *)0'),'f()'),
 'tmpl_nondep':('template <class T> constexpr int f(T) { return requires { %s; }; }'%c('(long *)0'),'f(1.0)'),
 'tmpl_nondep_v':('template <class T> constexpr int f(T) { return %s; }'%c('1'),'f(1.0)'),
 'conv_op':('template <class T> struct X { constexpr operator decltype(%s)() const { return 5; } };'%c('T()'),'requires { static_cast<int>(X<double>()); }'),
 'init_cap':('constexpr auto L = [](auto t) { return [b = requires { %s; }] { return b; }(); };'%c('t'),'L(1.0)'),
 'cnd':('template <class T> constexpr int f(T t) { return true ? requires { %s; } : 0; }'%c('t'),'f(1.0)'),
 'comma':('template <class T> constexpr int f(T t) { return requires { (0, %s); }; }'%c('t'),'f(1.0)'),
 'subscr':('template <class T> constexpr int f(T t) { return requires { In<sizeof(%s)>::v; }; }'%c('t'),'f(1.0)'),
 'macro':('#define CALL(F, X) F(X)\ntemplate <class T> constexpr int f(T t) { return requires { CALL(%s, t); }; }'%H,'f(1.0)'),
 'macro2':('#define NM %s\ntemplate <class T> constexpr int f(T t) { return requires { NM (t); }; }'%H,'f(1.0)'),
 'asdep':('template <class T> constexpr int f(T t) { return requires { requires requires { %s; }; }; }'%c('t'),'f(1.0)'),
 'decltypeauto':('template <class T> constexpr decltype(auto) g(T t) { return requires { %s; }; }'%c('t'),'g(1.0)'),
 'explinst':('template <class T> constexpr int f(T t) { return requires { %s; }; } '%c('t'),'f<double>(1.0)'),
 'crtp':('template <class T> struct X { constexpr int m() const requires requires(T t) { %s; }; constexpr int m() const { return -1; } }; template <class T> constexpr int X<T>::m() const requires requires(T t) { %s; } { return 5; }'%(c('t'),c('t')),'X<double>().m()'),
 'ttconstr':('template <class T> struct X { template <class U> requires requires(U u) { %s; } static constexpr int m(U, int) { return 5; } template <class U> static constexpr int m(U, long) { return -1; } };'%c('u'),'X<int>::m(1.0, 0)'),
}
QUAL={'':'h','::':'::h','N':'N::h'}
def mk(cn,pn,q):
  a,b=CFG[cn]
  t,p=pos('h' if q=='' else q+'h')[pn]
  if q=='W::':
    a='namespace W { '+a+' }'; b='namespace W { '+b+' }' if b else ''
  probe=p if p else 'f()'
  if pn=='nontmpl_ok' or p is None: pass
  s=PRE+a+'\n'+t+'\n'+b+'\nconstexpr int probe = '+probe+';\n'
  s+=''.join('static_assert(probe != %d, "V=%d");\n'%(v,v) for v in (-1,0,1,2,3,5,8,16))
  return s
MODE={'CM':['--c++20','--clang_version=210108','--no_defer_parse_function_templates','--instantiate=used'],
 'gpp':['--g++','--c++20','--no_defer_parse_function_templates','--instantiate=used']}
def run(bin,m,f,e):
  p=subprocess.run([A+'/'+bin+'/cpfe','--no_wrap_diagnostics','--no_code_gen']+MODE[m]+(['-DERASED'] if e else [])+[f],capture_output=True,text=True,env=env,cwd=A+'/gen',timeout=60)
  o=p.stdout+p.stderr
  if 'internal error' in o.lower() or 'assertion' in o.lower() and 'static assertion' not in o.lower() or p.returncode not in (0,2): return ('CRASH',o[:300])
  name='is spec-only' in o or 'spec-only' in o
  vals=tuple(re.findall(r'V=(-?\d+)',"\n".join(l for l in o.splitlines() if 'error' in l)))
  errs=[l for l in o.splitlines() if ' error' in l and 'V=' not in l]
  return ('NAME' if name else 'ERR' if errs else 'OK',vals,errs[:1])
def one(j):
  cn,pn,q,m=j
  f='%s/gen/%s_%s_%s_%s.cpp'%(A,cn,pn,q.strip(':') or 'u',m)
  open(f,'w').write(mk(cn,pn,q))
  g=run(os.environ.get('GB','bin-final'),m,f,False); e=run(os.environ.get('GB','bin-final'),m,f,True)
  if g[0]=='CRASH' or e[0]=='CRASH': r='CRASH'
  elif g[0]=='NAME': r='refused' if e[0]=='OK' else 'refused-both'
  elif g[:2]==e[:2]: r='same' if g[0]=='OK' else 'same-err'
  elif g[0]=='ERR' and e[0]=='OK': r='othererr'
  else: r='DIFF'
  return j,r,g,e
if __name__=='__main__':
  qs=sys.argv[1].split(',') if len(sys.argv)>1 else ['']
  ms=sys.argv[2].split(',') if len(sys.argv)>2 else ['CM']
  names=list(pos('h'))
  jobs=[(c,p,q,m) for m in ms for q in qs for c in CFG for p in names]
  import collections
  cnt=collections.Counter(); per={}
  with cf.ThreadPoolExecutor(2) as ex:
    for j,r,g,e in ex.map(one,jobs):
      cnt[r]+=1; per.setdefault((j[0],r),[]).append(j[1])
      if r in('DIFF','CRASH','othererr'): print(r,j,g,e)
  print(cnt)
  for k in sorted(per):
    if k[1].startswith('refused'): print(k,len(per[k]),' '.join(per[k])[:300])
