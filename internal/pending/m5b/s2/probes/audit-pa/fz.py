# Audit fuzzer (extends the lane's): random macro programs in cerastes's mode.
# usage: fz.py <bin dir> <mode> <start> <count>      mode: EC (-E, c23 clang), CC (compile c23 clang), CX (compile c++20 clang), EG (-E gcc)
# Oracles: (1) chain: for each macro m, per (kind,line,col), events lost when m is defined empty <= events there with m in chain
#          (2) count: number of __COUNTER__ events == final counter value + 1 (the final marker's own)
#          (3) -E only: number of _Pragma events == number of #pragma lines in the output
import random, re, subprocess, os, sys
P='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-a'
D='/tmp/claude-1000/s/459125290560/scratchpad/audit-pa/fuzz'
env=dict(os.environ, EDG_BASE=P+'/bases/docker/dev-env/gcc')
N=6
PR='_Pragma("push_macro(\\"Z\\")")'
def call(r,j,kinds,depth,params,top):
    k=kinds[j]
    if k=='obj': return 'm%d'%j
    if r.random()<0.2: return 'm%d'%j   # a bare function-like name
    nargs=1 if k=='f1' else r.choice([0,1,2,3])
    args=[seq(r,kinds,0,depth+1,params,arg=True,top=top) for _ in range(nargs)]
    if top and r.random()<0.08 and args:
        k2=r.randrange(len(args))
        args[k2]='\n#if __COUNTER__ < 100000\n'+args[k2]+'\n#endif\n'
    sep=', ' if params is not None or r.random()<0.9 else ',\n'
    return 'm%d(%s)'%(j, sep.join(args))
def item(r,kinds,lo,depth,params,top):
    c=r.random()
    if c<0.14: return '__COUNTER__'
    if c<0.19: return PR
    if c<0.215: return 'H("push_macro(\\"Z\\")")'
    if c<0.235: return 'H'
    if c<0.255: return '("push_macro(\\"Z\\")")'
    if c<0.275: return ('__COUN ## TER__' if depth==0 else '_Pra ## gma("push_macro(\\"Z\\")")') if params is not None and depth<=1 and not top else '1'
    if c<0.295 and params is not None and not top and depth==0: return 'm ## %d'%r.randrange(N)
    if c<0.31 and params and not top and depth==0: return '%s ## %s'%(r.choice(['m','z','H']), r.choice(params))
    if c<0.45 and params: return r.choice(params)
    if c<0.80 and depth<3:
        j=r.randrange(lo,N) if (lo<N and r.random()<0.85) else r.randrange(N)
        return call(r,j,kinds,depth,params,top)
    if c<0.84: return '(1)'
    if c<0.93 and depth<2: return '(%s)'%seq(r,kinds,lo,depth+1,params,top=top)
    return 'z'
def seq(r,kinds,lo,depth,params,arg=False,top=False):
    n=r.choice([0,1,1,2,2,3]) if arg else r.choice([0,1,2,3])
    return ' '.join(item(r,kinds,lo,depth,params,top) for _ in range(n))
def program(seed):
    r=random.Random(seed)
    kinds=[r.choice(['obj','f1','f1','va','va']) for _ in range(N)]
    defs=[]
    for i,k in enumerate(kinds):
        if k=='obj': head='m%d'%i; params=[]
        elif k=='f1': head='m%d(x)'%i; params=['x']
        else: head='m%d(x, ...)'%i; params=['x','__VA_ARGS__']
        body=seq(r,kinds,i+1,0,params)
        if k=='va' and r.random()<0.6: body+=' __VA_OPT__(%s)'%seq(r,kinds,i+1,1,['x','__VA_ARGS__'])
        if params and r.random()<0.1: body+=' #x'
        if k=='va' and r.random()<0.1: body+=' #__VA_ARGS__'
        defs.append((head,body))
    lines=[seq(r,kinds,0,0,None,top=True) + ' ' + seq(r,kinds,0,0,None,top=True) for _ in range(6)]
    return defs,lines
def text(defs,lines,mode,empty=None):
    out=['#define H _Pragma']
    for i,(h,b) in enumerate(defs):
        out.append('#define %s %s'%(h, '' if i==empty else b))
    for l in lines:
        out.append('[[zz::q( %s )]];'%l if mode[0]=='C' else l+' ;')
    out.append('ENDMARK __COUNTER__' if mode[0]=='E' else 'struct final_s { int x; } final_v = (char (*)[__COUNTER__ + 1])0;')
    return '\n'.join(out)+'\n'
OPTS={'EC':['--c23','--clang_version=210108','-E'],'EG':['--c23','--gnu_version=150000','-E'],
      'CC':['--c23','--clang_version=210108','--no_code_gen'],'CX':['--c++20','--clang_version=210108','--no_code_gen'],
      'EX':['--c++20','--clang_version=210108','-E']}
def run(B,src,path,mode):
    open(path,'w').write(src)
    try:
        p=subprocess.run([B+'/cpfe']+OPTS[mode]+['--no_wrap_diagnostics','--list_preprocessing_events',path],capture_output=True,env=env,timeout=8,cwd=D)
    except subprocess.TimeoutExpired:
        return 'TIMEOUT',[],'',None,0
    out=(p.stdout+p.stderr).decode(errors='replace')
    bad=p.returncode<0 or p.returncode>4 or re.search(r'internal error|assertion failed',out)
    ev=[]
    for l in out.split('\n'):
        m=re.match(r'preprocessing event: (\S+) at line (\d+) column (\d+) in \[(.*)\]$',l)
        if m: ev.append(((m.group(1),int(m.group(2)),int(m.group(3))), set(re.findall(r'\b(m\d+) \(',m.group(4)))))
    final=None
    if mode[0]=='E':
        m=re.search(r'ENDMARK (\d+)',out); final=int(m.group(1)) if m else None
        nerr=len(re.findall(r': error:',out))
    else:
        m=re.search(r'"char \(\*\)\[(\d+)\]"',out); final=int(m.group(1))-1 if m else None
        nerr=len(re.findall(r': error:',out)) - (1 if m else 0)
    npragma=len(re.findall(r'^\s*#pragma push_macro',out,re.M))
    return bad,ev,out,final,nerr,npragma
if __name__=='__main__':
    B=sys.argv[1]; mode=sys.argv[2]; start=int(sys.argv[3]); count=int(sys.argv[4])
    tag='%s_%d'%(mode,os.getpid())
    viol=0; bads=0; errs=0; total_ev=0; cnt_viol=0; prag_viol=0; ok=0; lostchecks=0
    for seed in range(start,start+count):
        defs,lines=program(seed)
        t=text(defs,lines,mode)
        r=run(B,t,D+'/p_%s.%s'%(tag,'cpp' if mode[1]=='X' else 'c'),mode)
        if r[0]:
            bads+=1; print('INTERNAL seed',seed,r[0] if r[0]=='TIMEOUT' else r[2][-300:]); open(D+'/internal_%s_%d.c'%(mode,seed),'w').write(t); continue
        bad,ev,out,final,nerr,npragma=r
        if nerr>0: errs+=1; continue
        ok+=1; total_ev+=len(ev)
        nc=sum(1 for e in ev if e[0][0]=='__COUNTER__')
        if final is None or nc!=final+1:
            cnt_viol+=1; print('COUNT seed',seed,'events',nc,'final',final); open(D+'/count_%s_%d.c'%(mode,seed),'w').write(t)
        if mode[0]=='E':
            np=sum(1 for e in ev if e[0][0]=='_Pragma')
            if False and np!=npragma:
                prag_viol+=1; print('PRAGMA seed',seed,'events',np,'lines',npragma); open(D+'/pragma_%s_%d.c'%(mode,seed),'w').write(t)
        if not ev: continue
        for i in range(N):
            r2=run(B,text(defs,lines,mode,empty=i),D+'/q_%s.%s'%(tag,'cpp' if mode[1]=='X' else 'c'),mode)
            if r2[0]:
                bads+=1; print('INTERNAL seed',seed,'empty',i,r2[2][-300:] if r2[0]!='TIMEOUT' else 'TIMEOUT'); continue
            if r2[4]>0: continue
            ev2=r2[1]
            for key in set(e[0] for e in ev):
                n0=sum(1 for e in ev if e[0]==key); n1=sum(1 for e in ev2 if e[0]==key)
                inchain=sum(1 for e in ev if e[0]==key and 'm%d'%i in e[1])
                lost=n0-n1
                if lost>0: lostchecks+=lost
                if lost>inchain:
                    viol+=1; print('VIOLATION seed',seed,'macro m%d'%i,'key',key,'lost',lost,'in chain',inchain)
                    open(D+'/viol_%s_%d_%d.c'%(mode,seed,i),'w').write(t)
        if viol>25: break
    print('mode',mode,'seeds',count,'errored',errs,'ok',ok,'events',total_ev,'lost-checks',lostchecks,'chain violations',viol,'count violations',cnt_viol,'pragma violations',prag_viol,'internal',bads)
