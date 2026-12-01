import os,re,sys,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from an import load,kind
rows=load(sys.argv[1]); vdir=sys.argv[2]
allc=sorted({re.sub(r'\.vpr(\.map)?$','',f) for f in os.listdir(vdir)})
def fam(n):
    m=re.match(r'(e1e2[a-z]_[a-z0-9]+)_',n)
    return m.group(1)+"_*" if m else "older (other prefixes)"
per=collections.defaultdict(collections.Counter)
for n,l,m,p in rows: per[n][kind(m)]+=1
kinds=collections.Counter(kind(r[2]) for r in rows)
print("cases:",len(allc),"files with problems:",len(per),"lines:",len(rows))
print("by kind (a kind marked NEW is not one of ALLOC/ZERO/FORALL/OLD):")
for k,v in kinds.most_common(): print("  %5d %s%s"%(v,"" if k.split(":")[0].split(" ")[0] in ("ALLOC","ZERO","FORALL","OLD[label]") else "NEW ",k))
fams=collections.defaultdict(lambda:[0,0,collections.Counter()])
for n in allc:
    f=fam(n); t=fams[f]; t[0]+=1
    if n in per: t[1]+=1; t[2].update(k.split(":")[0].split(" ")[0] for k in per[n].elements())
print("by family:")
for f,t in sorted(fams.items()): print("  %-28s cases %5d with problems %4d %s"%(f,t[0],t[1],dict(t[2])))
old=sorted(n for n in per if any(k.startswith("OLD") for k in per[n]))
print("cases with the old[label] kind: %d; also ALLOC in the same file: %d"%(len(old),len([n for n in old if any(k.startswith("ALLOC") for k in per[n])])))
byline=collections.defaultdict(set)
for n,l,m,p in rows: byline[(n,l)].add(kind(m).split(":")[0].split(" ")[0])
print("old[label] lines %d, of which the same line also draws FORALL: %d"%(len([k for k,v in byline.items() if "OLD[label]" in v]),len([k for k,v in byline.items() if "OLD[label]" in v and "FORALL" in v])))
for n in sorted(per):
    if not n.startswith("e1e2f_wmat_") and not n.startswith("e1e2f_cube_"): print("  NON-wmat/cube case with problems:",n,dict(per[n]))
