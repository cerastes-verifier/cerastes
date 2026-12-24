import os,re,shutil,subprocess,sys
from pathlib import Path
S=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1'); A=S/'audit-f'
B=S/'base/vpr'; N=S/'il-analyst/w-vpr'
progs=['tests/memory/own_tree_join.c.c23.vpr','tests/memory/own_nodes_folder_wrap.c.c23.vpr','tests/memory/own_nodes_folder_add.c.c23.vpr','tests/memory/negative/own_payload_shared_record.c.c23.vpr','tests/memory/own_list_call_two_null_folds.c.c23.vpr','tests/memory/own_list_loop_backedge_two_deep.c.c23.vpr']
w=A/'mut'; shutil.rmtree(w,ignore_errors=True)
def run(rel,lines,maptext):
    b=w/'b'; n=w/'n'
    for r in (b,n):
        shutil.rmtree(r,ignore_errors=True)
        (r/rel).parent.mkdir(parents=True)
    shutil.copy(B/rel,b/rel); shutil.copy(str(B/rel)+'.map',str(b/rel)+'.map')
    (n/rel).write_text('\n'.join(lines)); Path(str(n/rel)+'.map').write_text(maptext)
    p=subprocess.run([sys.executable,str(S/'tools/unnest.py'),str(b),str(n)],capture_output=True,text=True)
    return p.returncode,(p.stdout+p.stderr).strip().split('\n')
def dropmap(maptext,ln):
    out=[]
    for l in maptext.split('\n'):
        if not l: out.append(l); continue
        f=l.split('\t'); k=int(f[0])
        if k==ln: continue
        if k>ln: f[0]=str(k-1)
        out.append('\t'.join(f))
    return '\n'.join(out)
for rel in progs:
    L=(N/rel).read_text().split('\n'); M=Path(str(N/rel)+'.map').read_text()
    rc,o=run(rel,L,M)
    print('==',rel,'unchanged rc',rc, '| NOTE' if any('NOTE' in x for x in o) else '')
    # indices of assert/fold lines inside a nested block
    depth=[];inside=[]
    stack=[];d=0
    for i,l in enumerate(L):
        s=l.strip(); dl=s.count('{')-s.count('}')
        if s.startswith('if (((((') and s.endswith('{'): stack.append(d)
        elif dl<0 and stack and d+dl==stack[-1]: stack.pop()
        elif stack and (s.startswith('assert') or s.startswith('fold ')): inside.append(i)
        d+=dl
    res={}
    miss=[]
    step=max(1,len(inside)//60)
    for i in inside[::step]:
        l2=L[:i]+L[i+1:]; m2=dropmap(M,i+1)
        rc,_=run(rel,l2,m2)
        res[rc]=res.get(rc,0)+1
        if rc==0: miss.append((i+1,L[i].strip()[:160]))
    print('  nested rows',len(inside),'dropped one by one (every %d):'%step,res)
    for x in miss[:12]: print('   ACCEPTED drop of',x)
shutil.rmtree(w,ignore_errors=True)
