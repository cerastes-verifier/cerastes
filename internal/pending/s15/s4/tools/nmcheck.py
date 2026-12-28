# the model's external set against the symbols of two compilers
import re,subprocess,sys,os,collections
A='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/audit-p2'
sys.argv=['x','p3','0','0']; exec(open(A+'/fuzz.py').read().split("TAG=sys.argv")[0])
src0=open(A+'/fuzz.py').read()
g2=src0.split('def run(seed)')[0].replace("return src,mut,unk","return src,ext,edge"); ns={}; exec(g2,ns)
C=collections.Counter()
for s in range(0,120):
    src,ext,edge=ns['gen'](s); f=f'{A}/nat/n{s}.cpp'; open(f,'w').write(src.replace('#include <cerastes.h>',''))
    for cc in('g++','clang++'):
        q=subprocess.run([cc,'-std=c++20','-O0','-w','-c',f,'-o',f+'.o'],capture_output=True,text=True)
        if q.returncode: C[cc+' error']+=1; print(s,q.stderr[:200]); continue
        sy=subprocess.run(['nm','-C',f+'.o'],capture_output=True,text=True).stdout
        got={m[1].split('::')[-1] for m in re.finditer(r'^[0-9a-f]+ [DBRGSVu] (\S.*)$',sy,re.M)}
        C[cc+(' same' if got==ext else ' DIFF')]+=1
        if got!=ext: print(s,cc,sorted(got^ext))
    os.remove(f); 
    for o in (f+'.o',):
        if os.path.exists(o): os.remove(o)
print(dict(C))
