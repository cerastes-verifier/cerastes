#!/usr/bin/env python3
"""judge.py: for each swept program, map Silicon's errors on the transformed text back to (category, C line) through
the .origin file and the base map, and compare with the test's expect: lines."""
import re, os, sys, collections
S='/tmp/claude-1000/s/688812676255/scratchpad/spike2'
R='/home/matt/Documents/cerastes/cerastes'
IDS=[('Assert might fail','assert.failed'),('Postcondition of','postcondition.violated'),('Exhale might fail','exhale.failed'),
     ('Loop invariant','invariant.'),('Folding','fold.failed'),('Unfolding','unfold.failed'),('The precondition','call.precondition'),
     ('Assignment might fail','assignment.failed'),('termination','termination.failed'),('might not terminate','termination.failed'),('Inhale','inhale.failed')]
rows=[]; times={}
for ln in open(S+'/sweep.txt'):
    if ' :: new.' not in ln or ln.startswith(' '): continue
    rel,rest=ln.rstrip('\n').split(' :: ',1)
    n=rel.replace('/','_'); new=S+'/new.'+n; base=S+'/'+n
    m=re.search(r'rc=(\d+) ([\d.]+)s',rest); rc=int(m.group(1)); t=float(m.group(2))
    org=[int(x) for x in open(new+'.origin').read().split('\n') if x!='']
    bmap=collections.defaultdict(list)
    for l in open(base+'.map'):
        p=l.rstrip('\n').split('\t')
        if len(p)>=6 and p[0].isdigit(): bmap[int(p[0])].append((p[1],p[2],int(p[4])))
    got=set(); raw=[]
    log=open(new+'.log',errors='replace').read()
    if rc==124: got.add(('TIMEOUT',0))
    for e in re.finditer(r'\[\d+\] (.*?)\((?:new\.)?[^@()]*@(\d+)\.\d+--',log,re.S):
        msg,vl=e.group(1),int(e.group(2)); o=org[vl-1] if vl-1<len(org) else 0
        cands=bmap.get(o,[])
        sid=next((i for k,i in IDS if k in msg),None)
        c=[x for x in cands if sid and x[0].startswith(sid)] or cands
        if 'not be preserved' in msg: c=[x for x in cands if 'preserved' in x[0]] or c
        if 'not hold on entry' in msg: c=[x for x in cands if 'established' in x[0]] or c
        if c: got.add((c[0][1],c[0][2]))
        else: got.add(('UNMAPPED:'+msg[:50].replace('\n',' '),vl))
    src=re.sub(r'\.(c23|c\+\+20)\.vpr$','',rel); exp=set(); ver=False
    for l in open(os.path.join(R,src),errors='replace'):
        if not l.startswith('//'): break
        m2=re.match(r'// expect: error (\S+) @ L(\d+)',l)
        if m2: exp.add((m2.group(1),int(m2.group(2))))
        if l.startswith('// expect: verified'): ver=True
    ok = (not got) if ver else (got==exp)
    rows.append((ok,rel,'verified' if ver else sorted(exp),sorted(got) if got else 'verified',t))
bad=[r for r in rows if not r[0]]
print('programs:',len(rows),' same as expect:',len(rows)-len(bad),' different:',len(bad))
for r in bad: print('DIFF',r[1].replace('tests/memory/','tm/'),'| expect',r[2],'| new',r[3],'| %.1fs'%r[4])
ts=sorted(r[4] for r in rows); print('time new: total %.0fs, median %.1fs, max %.1fs'%(sum(ts),ts[len(ts)//2] if ts else 0,ts[-1] if ts else 0))
