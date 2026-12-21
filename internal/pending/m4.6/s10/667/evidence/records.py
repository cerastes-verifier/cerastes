import re,sys,collections,json
sys.path.insert(0,'.')
from cmp import AE
def parse(path):
    recs={}
    cur=None; started=False
    with open(path,errors='replace') as f:
        for line in f:
            m=re.match(r'macro_invocation_record#(\d+)',line)
            if m:
                cur=int(m.group(1)); recs[cur]={'parent':None,'name':None,'seq':None}; started=True; continue
            if not started: continue
            if cur is None: continue
            if line.startswith('parent_macro_index:'): recs[cur]['parent']=int(line.split(':')[1])
            elif line.startswith('assoc_macro:'):
                m2=re.search(r'macro@[0-9a-f]+: (\S+)',line); recs[cur]['name']=m2.group(1) if m2 else None
            elif line.startswith('start.seq:'): recs[cur]['seq']=int(line.split(':')[1])
            elif line.strip()=='' : continue
            elif not re.match(r'(end\.seq|end\.column|start\.column|start\.\w+|end\.\w+|parent_macro_index|assoc_macro)',line):
                break   # left the records
    return recs
def root(recs,i):
    seen=0
    while recs[i]['parent'] not in (0,None) and recs[i]['parent']>0:
        i=recs[i]['parent']; seen+=1
        if seen>100: break
    return i
if __name__=='__main__':
    path=sys.argv[1]
    recs=parse(path)
    print(path,'records',len(recs))
    byname=collections.Counter(); noroot=collections.Counter(); noroot_all=collections.Counter()
    for i,r in recs.items():
        if i==0 or r['name'] is None: continue
        rt=root(recs,i)
        pos=recs[rt]['seq']
        if r['name'] in AE:
            byname[r['name']]+=1
            if not pos: noroot[(r['name'],recs[rt]['name'])]+=1
        if not pos: noroot_all[recs[rt]['name']]+=1
    print('listed-name records:',sum(byname.values()),dict(byname))
    print('listed-name records with a root without position:',sum(noroot.values()),dict(noroot))
    print('roots without position (all macros):',sum(noroot_all.values()),dict(noroot_all.most_common(15)))
