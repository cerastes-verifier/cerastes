# sz.py <file> [libc++]: a file of declarations; each `//? T` line is a type. sizes by g++-16, g++-15, clang, the front end (j3), and j3's verdict on sizeof(pair<T,char>) or, for `//! T`, sizeof(T)
import sys,re,subprocess,os
S=os.environ['S'];f=sys.argv[1]; lx=len(sys.argv)>2; src=open(f).read(); T=re.findall(r'^//([?!]) (.*)$',src,flags=re.M)
inc='#include <utility>\n'
def run(cc):
    m=inc+src+'\n#include <cstdio>\nint main(){'+''.join('std::printf("%%zu/%%zu ",sizeof(%s),alignof(%s));'%(t,t) for _,t in T)+'}\n'
    e=f+'.exe'; p=subprocess.run(cc+['-std=c++20','-w','-x','c++','-','-o',e],input=m,capture_output=True,text=True)
    if p.returncode: return ['ERR '+p.stderr[:300]]*len(T)
    r=subprocess.run([e],capture_output=True,text=True).stdout.split(); os.unlink(e); return r
V=[run(['clang++-21','-stdlib=libc++'])] if lx else [run(c) for c in (['g++-16'],['g++-15'],['clang++-21'],['clang++-21','--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15'])]
opt=['--stdlib=libc++'] if lx else []
def drv(which,L):
    g=f+'.q.cpp'; open(g,'w').write('\n'.join(L)+'\n'); p=subprocess.run([S+'/frozen/'+which+'/cerastes','verify',*opt,'--cerastes_verify_selftest=silicon_timeout',g],capture_output=True,text=True); os.unlink(g); return p.stdout+p.stderr,g
L=(inc+src+'\ntemplate<unsigned long, unsigned long> struct SzZ;').split('\n'); wh={}
for i,(_,t) in enumerate(T): L.append('SzZ<sizeof(%s), alignof(%s)> v%d;'%(t,t,i)); wh[len(L)]=i
o,_=drv('j3',L); fe={}
for m in re.finditer(r'line (\d+): error[^\n]*\n?[^\n]*SzZ<(\d+)UL, (\d+)UL>',o): fe[wh.get(int(m.group(1)))]=m.group(2)+'/'+m.group(3)
def verdict(which):
    L=('#include <cerastes.h>\n'+inc+src).split('\n'); wh={}; r={}
    for i,(k,t) in enumerate(T): L.append('unsigned long f%d() { return sizeof(%s); }'%(i,'std::pair<%s, char>'%t if k=='?' else t)); wh[len(L)]=i
    o,g=drv(which,L)
    for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*)'%re.escape(g),o): r.setdefault(wh.get(int(m.group(1))),m.group(2))
    return r
R=verdict('j3'); B=verdict('base')
for i,(k,t) in enumerate(T): print(t.ljust(40),'compilers',*[v[i] for v in V],'| FE',fe.get(i),'| j3',(R.get(i) or 'ACCEPTED')[:150],'| base',(B.get(i) or 'ACCEPTED')[:60])
