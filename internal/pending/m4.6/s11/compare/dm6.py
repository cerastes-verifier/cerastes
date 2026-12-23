import os, re, itertools
from dm import *
import dm
PRE='#define E\n#define EE E\n#define Z()\n#define ONE 1\n#define ID(x) x\n#define FWD(...) F(__VA_ARGS__)\n'
ARGS=['','E','EE','Z()','1','ONE','ID()','ID(E)']
def invocations(named):
    out=[]
    if named==0:
        out=['F(%s)'%a for a in ARGS]+['F(,)','F(E,E)','F(1,)','F(,1)','F(1,2)','FWD()','FWD(E)','FWD(Z())','FWD(,)','F(())','F("")']
    elif named==1:
        out=['F(0)','F()','F(E)','F(,)','F(0,1,2)','F(0,1,)','F(0,,)']+['F(0,%s)'%a for a in ARGS]+['F(E,%s)'%a for a in ARGS]+['FWD(0)','FWD(0,)','FWD(0,E)','FWD(0,Z())']
    else:
        out=['F(0,1)','F(0,1,)','F(,)','F(0,)','F(E,E)','FWD(0,1)','FWD(0,1,)']+['F(0,1,%s)'%a for a in ARGS]
    return out
BODIES={'opt':{0:'#define F(...) <0 __VA_OPT__(,) __VA_ARGS__>\n',1:'#define F(a, ...) <a __VA_OPT__(,) __VA_ARGS__>\n',2:'#define F(a, b, ...) <a, b __VA_OPT__(,) __VA_ARGS__>\n'},
 'opt_body':{0:'#define F(...) <0 __VA_OPT__(, __VA_ARGS__)>\n',1:'#define F(a, ...) <a __VA_OPT__(, __VA_ARGS__)>\n'},
 'opt_str':{0:'#define F(...) <#__VA_ARGS__ __VA_OPT__(y) #__VA_OPT__(z __VA_ARGS__)>\n',1:'#define F(a, ...) <a __VA_OPT__(y) #__VA_OPT__(z __VA_ARGS__)>\n'},
 'gnu':{0:'#define F(...) <0, ## __VA_ARGS__>\n',1:'#define F(a, ...) <a, ## __VA_ARGS__>\n',2:'#define F(a, b, ...) <a, b, ## __VA_ARGS__>\n'},
 'gnu_named':{0:'#define F(x...) <0, ## x>\n',1:'#define F(a, x...) <a, ## x>\n'},
}
def toks(s): return re.findall(r'"(?:\\.|[^"\\])*"|\w+|[^\s\w]', s)
def pp(tool, p, cpp):
    if tool=='edg':
        inc = env['EDG_CLANG_INCL_SCRAPE' if cpp else 'EDG_CLANG_CINCL_SCRAPE'].split(':')
        r=run([env['CPFE'],'--clang_version='+env['EDG_CLANG_VER_SCRAPE']]+['--sys_include='+d for d in inc]+['--c++20' if cpp else '--c23','-E',p],env=dict(os.environ,EDG_BASE=env['EDG_BASE']))
    else:
        r=run([env[tool+('_CXX' if cpp else '_CC')],'-std=c++20' if cpp else '-std=c23','-E','-P',p])
    out=r.stdout.decode()
    res={}
    for l in re.split(r'(?=\bK\d+ :)', ' '.join(x for x in out.split('\n') if not x.startswith('#'))):
        m=re.match(r'(K\d+) :(.*)',l)
        if m: res[m.group(1)]=toks(m.group(2))
    return res
counts={}
for kind,bs in BODIES.items():
    for named,body in bs.items():
        inv=invocations(named)
        text=PRE+body+''.join('K%d : %s ;\n'%(i,u) for i,u in enumerate(inv))
        for cpp in (False,True):
            p='%s/va_%s%d.%s'%(dm.D,kind,named,'cpp' if cpp else 'c'); open(p,'w').write(text)
            r={t:pp(t,p,cpp) for t in ('edg','CERASTES_GCC','CERASTES_CLANG')}
            for i,u in enumerate(inv):
                k='K%d'%i
                e,g,c=(r[t].get(k) for t in ('edg','CERASTES_GCC','CERASTES_CLANG'))
                counts[kind]=counts.get(kind,0)+1
                if not (e==g==c):
                    f=lambda x: None if x is None else ''.join(x)
                    print('%-9s named=%d %-3s %-10s edg=%s gcc=%s clang=%s'%(kind,named,'c++' if cpp else 'c',u,f(e),f(g),f(c)))
print('compared (invocation x language):',counts)
