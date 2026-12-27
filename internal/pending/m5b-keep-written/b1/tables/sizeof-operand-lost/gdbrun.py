import csv, subprocess, os, sys
from concurrent.futures import ThreadPoolExecutor
W='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written'
ENV=dict(os.environ)
for l in subprocess.run(['bash','-c','. %s/build/env.sh; env -0'%W],capture_output=True,text=True,check=True).stdout.split('\0'):
    if '=' in l: k,v=l.split('=',1); ENV[k]=v
rows=[]
for fn in ('raw.tsv','raw-template.tsv'):
    for r in csv.DictReader(open(fn),delimiter='\t',quoting=csv.QUOTE_NONE):
        if r['probe'][0]=='M' or (r.get('operand')=='G' and r.get('form') in ('sizeof','typeof','alignof')):
            rows.append(r)
def one(r):
    p=r['probe']
    ext='c' if r.get('lang')=='c' else 'cpp'
    std='--c23' if ext=='c' else '--c++20'
    il='gdb_il/%s.il'%p
    e=dict(ENV, IL=os.path.abspath(il))
    cmd=['timeout','60','gdb','-batch','-nx','-ex','catch syscall exit_group','-ex','run','-ex','source gdbck.py','--args','/bin/sh','./run.sh','probes/%s.%s'%(p,ext),std,'--il_display']
    with open(il,'w') as fh:
        subprocess.run(cmd,stdout=fh,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,env=e)
    out=open(il,errors='replace').read()
    return p,[l for l in out.split('\n') if l.startswith('CK')]
os.makedirs('gdb_il',exist_ok=True)
with ThreadPoolExecutor(6) as pool:
    res=list(pool.map(one,rows))
with open('raw-constants.tsv','w') as f:
    for p,l in res:
        for x in l: f.write(p+'\t'+x+'\n')
print(len(rows),'probes',sum(len(l) for p,l in res),'constants')
