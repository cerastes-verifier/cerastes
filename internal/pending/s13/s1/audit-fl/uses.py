import re,sys,collections
from pathlib import Path
S=Path(sys.argv[1]); out=collections.defaultdict(list)
for f in list((S/'f1/vpr').rglob('*.vpr'))+list((S/'f1/st').glob('*.vpr')):
    t=f.read_text()
    if 'predicate PL_' not in t: continue
    nodes=set(re.findall(r"\(p, [0-9]+\), 0\)\.(v_ptr_struct_\w+)\)\)?, write\)",'\n'.join(l for l in t.split('\n') if 'PL_' in l and 'acc(PL_' in l and '(p' in l)))
    ls=t.split('\n'); i=0
    while i<len(ls):
        if ls[i].startswith('method '):
            j=i+1; cl={'requires':[],'ensures':[]}
            while j<len(ls) and ls[j].startswith('  ') and (m:=re.match(r"  (requires|ensures|decreases) ?(.*)$",ls[j])):
                if m.group(1) in cl: cl[m.group(1)].append((j,m.group(2)))
                j+=1
            if j<len(ls) and ls[j].strip()=='{':
                for kw,c in cl.items():
                    tx=' '.join(x for _n,x in c)
                    if 'acc(PL_' not in tx: continue
                    for r in dict.fromkeys(re.findall(r"acc\(loc\(block_of\(([\w$']+)\), \(-1\)\)\.tok\)",tx)):
                        if re.search(rf"acc\(PL_\w+\((?:{re.escape(r)}|loc\(member\({re.escape(r)}, [0-9]+\), 0\)\.\w+)\), write",tx): continue
                        cells=set(re.findall(rf"acc\((?:loc\(member\({re.escape(r)}, [0-9]+\), 0\)|{re.escape(r)})\.(v_\w+)\)",tx))
                        out[(str(f).split('/f1/')[1],ls[i].split('(')[0],kw,r)]=(sorted(cells),bool(cells&nodes))
            i=j
        else: i+=1
fs={k[0] for k in out}; print(len(fs),'files,',len(out),'sites; with a node-pointer cell:',sum(v[1] for v in out.values()))
for k,v in list(out.items())[:40]: print(k,v)
