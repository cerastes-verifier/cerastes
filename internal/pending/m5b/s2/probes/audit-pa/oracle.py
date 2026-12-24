# usage: oracle.py <bin dir> <mode: E|C> <file> [macro index]   -- re-check the lane's oracle on one saved program
import re, subprocess, os, sys
P='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-a'
D='/tmp/claude-1000/s/459125290560/scratchpad/audit-pa/fuzz'
env=dict(os.environ, EDG_BASE=P+'/bases/docker/dev-env/gcc')
def run(B, src, path, opts):
    open(path,'w').write(src)
    p=subprocess.run([B+'/cpfe']+opts+['--no_wrap_diagnostics','--list_preprocessing_events',path],capture_output=True,env=env,timeout=60, cwd=D)
    out=(p.stdout+p.stderr).decode(errors='replace')
    bad=p.returncode<0 or p.returncode>4 or re.search(r': internal error:|assertion failed',out)
    ev=[]
    for l in out.split('\n'):
        m=re.match(r'preprocessing event: (\S+) at line (\d+) .*? in \[(.*)\]$',l)
        if m: ev.append((int(m.group(2)), set(re.findall(r'\b(m\d+) \(',m.group(3))), m.group(1)))
    return bad,ev,out
def check(B, text, opts, tag, only=None, verbose=False):
    bad,ev,out=run(B,text,D+'/o_p.c',opts)
    res=[]
    if bad: return [('INTERNAL',out[-300:])]
    lines=text.split('\n')
    idx=[int(m.group(1)) for l in lines for m in [re.match(r'#define m(\d+)\b',l)] if m]
    for i in idx:
        if only is not None and i!=only: continue
        t2='\n'.join(re.sub(r'^(#define m%d(\([^)]*\))?) .*$'%i, r'\1 ', l) if re.match(r'#define m%d\b'%i,l) else l for l in lines)
        bad2,ev2,out2=run(B,t2,D+'/o_q.c',opts)
        if bad2: res.append(('INTERNAL-empty',i,out2[-300:])); continue
        for ln in sorted(set(e[0] for e in ev)):
            n0=sum(1 for e in ev if e[0]==ln); n1=sum(1 for e in ev2 if e[0]==ln)
            inchain=sum(1 for e in ev if e[0]==ln and 'm%d'%i in e[1])
            if n0-n1>inchain: res.append(('VIOLATION','m%d'%i,'line',ln,'lost',n0-n1,'inchain',inchain))
    return res
if __name__=='__main__':
    B=sys.argv[1]; mode=sys.argv[2]
    opts={'E':['--c23','--gnu_version=150000','-E'],'EC':['--c23','--clang_version=210108','-E'],'C':['--c23','--clang_version=210108','--no_code_gen']}[mode]
    for f in sys.argv[3:]:
        print(os.path.basename(f), check(B, open(f).read(), opts, mode))
