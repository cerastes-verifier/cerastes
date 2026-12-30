import re,subprocess,sys
A=sys.argv[1]; drv=sys.argv[2]
src=open(A+'/edg.cpp').read().split('\n'); bad=[]
for it in range(12):
    open(A+'/edgl.cpp','w').write('\n'.join(src))
    r=subprocess.run([drv,'verify','--cerastes_verify_selftest=silicon_timeout',A+'/edgl.cpp'],capture_output=True,text=True)
    o=r.stdout+r.stderr
    ls=sorted(set(int(x) for x in re.findall(r'edgl.cpp", line (\d+): error',o)))
    if it==0: print(o[:300])
    new=[l for l in ls if src[l-1].startswith('static_assert')]
    print(it,len(ls),len(new),flush=True)
    if not new: break
    for l in new: bad.append(src[l-1]); src[l-1]=''
open(A+'/diff.txt','w').write('\n'.join(bad))
