# sys.py <list file> <tag> : for every header: its complete classes by clang's dump (C++20); g++-16 and the front end by static_assert; j3's and the base's verdict on sizeof
import re,sys,os,subprocess,collections,concurrent.futures as cf
S=os.environ['S'];A=os.environ['A']; H=[l.strip() for l in open(sys.argv[1]) if l.strip()]; O=A+'/sys/'
def sh(c,**k): 
    p=subprocess.run(c,capture_output=True,text=True,timeout=300,**k); return p.stdout+p.stderr,p.returncode
def one(a):
    i,h=a; f=O+'%s%d.cpp'%(sys.argv[2],i); pre='#include <cstddef>\n#include <cstdint>\n#include <cstdio>\n#include <sys/types.h>\n#include <sys/socket.h>\n#include <%s>\n'%h; n0=pre.count('\n')
    open(f,'w').write(pre); o,rc=sh(['clang++-21','-std=c++20','-w','-fsyntax-only','-Xclang','-fdump-record-layouts-complete',f])
    if rc: os.unlink(f); return h,None
    rec={}
    for b in o.split('*** Dumping AST Record Layout')[1:]:
        m=re.search(r'^\s*0 \| (?:struct|class|union) (.*?)(?: \(empty\))?$',b,flags=re.M); z=re.search(r'\[sizeof=(\d+),.*?align=(\d+)',b,flags=re.S)
        if m and z and not re.search(r'unnamed|anonymous|lambda|\(at |^std::|__gnu_cxx',m.group(1)): rec[m.group(1).strip()]=(int(z.group(1)),int(z.group(2)))
    if not rec: os.unlink(f); return h,({},{},{},{},{},False)
    T=list(rec); e=f+'.exe' # the dump is made before a trailing __attribute__ is read: the values are printed by a program
    for q in range(6):
        open(f,'w').write(pre+'int main() {\n'+''.join('printf("%%zu %%zu\\n", sizeof(%s), alignof(%s));\n'%(n,n) for n in T)+'}\n')
        o,rc=sh(['clang++-21','-std=c++20','-w','-ferror-limit=0',f,'-o',e])
        if rc==0: break
        bad={int(m.group(1))-n0-2 for m in re.finditer(re.escape(f)+r':(\d+):\d+: error',o)}
        T=[n for j,n in enumerate(T) if j not in bad]
    if rc or not T: os.unlink(f); return h,({},{},{},{},{},False)
    o,_=sh([e]); os.unlink(e); rec={n:tuple(int(y) for y in l.split()) for n,l in zip(T,o.split('\n'))}
    def lines(o,rx): 
        r={}
        for m in re.finditer(rx,o):
            l=int(m.group(1))-n0-1
            if 0<=l<len(T): r.setdefault(T[l],m.group(2))
        return r
    kw=lambda n:n
    open(f,'w').write(pre+''.join('static_assert(sizeof(%s) == %d && alignof(%s) == %d, "LAYOUT");\n'%(n,rec[n][0],n,rec[n][1]) for n in T))
    og,_=sh(['g++-16','-std=c++20','-w','-fmax-errors=0','-fsyntax-only',f]); g=lines(og,re.escape(f)+r':(\d+):\d+: error([^\n]*)')
    of,_=sh([A+'/fe.sh','16',f]); fe=lines(of,r'"%s", line (\d+): error([^\n]*)'%re.escape(f)); bad='catastrophic' in of or re.search(r'"(?!%s)[^"]*", line \d+: error'%re.escape(f),of)
    v=[]
    for d in ('j3','base'):
        r={}
        for k in range(0,len(T),90):
            open(f,'w').write('#include <cerastes.h>\n'+pre+''.join('unsigned long f%d() { return sizeof(%s); }\n'%(k+j,n) for j,n in enumerate(T[k:k+90])))
            o,_=sh([S+'/frozen/'+d+'/cerastes','verify','--cerastes_verify_selftest=silicon_timeout',f])
            for m in re.finditer(r'"%s", line (\d+): (?:catastrophic )?error([^\n]*)'%re.escape(f),o):
                l=int(m.group(1))-n0-2+k
                if k<=l<len(T): r.setdefault(T[l],m.group(2))
        v.append(r)
    os.unlink(f); return h,(rec,g,fe,v[0],v[1],bad)
seen=set(); C=collections.Counter()
with cf.ThreadPoolExecutor(3) as ex:
    for h,x in ex.map(one,enumerate(H)):
        if x is None: C['header does not compile']+=1; continue
        C['headers']+=1
        if not x[0]: continue
        rec,g,fe,j,b,bad=x
        if bad: C['front end rejects']+=1
        for n in rec:
            if n in seen: continue
            seen.add(n); C['classes']+=1
            gd='LAYOUT' in g.get(n,'') ; fd='LAYOUT' in fe.get(n,'')
            if gd or fd: C['differ']+=1; print('DIFFERS',h,n,rec[n],'g++' if gd else '','FE' if fd else '','j3:',j.get(n,'ACCEPTED')[:90],'base:',b.get(n,'ACCEPTED')[:60],flush=True)
            if 'compute differently' in j.get(n,''): C['(f) refuses']+=1; print('REFUSED-BY-F',h,n,'base:',b.get(n,'ACCEPTED')[:60],j[n][-160:],flush=True)
            elif n in j and n not in b: print('J3-ONLY',h,n,j[n][:150],flush=True)
print(C)
