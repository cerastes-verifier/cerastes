import re,glob,csv
exec(open('lost.py').read().split("jobs = []")[0].replace('WORK, FE, W = sys.argv[1], sys.argv[2], sys.argv[3]','WORK,FE,W="/tmp",None,"/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written"'))
meta={}
for fn in ('raw.tsv','raw-template.tsv'):
    for r in csv.DictReader(open(fn),delimiter='\t',quoting=csv.QUOTE_NONE):
        meta[r['probe']]=r
def has_marker(ents,a,seen):
    if a in seen: return False
    seen.add(a)
    e=ents[a]
    if e['kind']=='expr-node' and (get(e,'kind')=='enk_c11_generic' or get(e,'operation.kind')=='eok_question'): return True
    for n,v in e['fields']:
        if n=='next': continue
        for t in REF.findall(v):
            if t in ents and ents[t]['kind'] in ('expr-node','constant') and has_marker(ents,t,seen): return True
    return False
out=[]
for p in sorted(meta):
    ents=parse(open('il/%s.il'%p).read())
    for a,e in ents.items():
        if e['kind']!='local-expr-node-ref': continue
        for n,v in e['fields']:
            if n=='constant-expr referrer':
                t=REF.findall(v)[0]
                c=ents.get(t)
                if c and get(c,'expr'):
                    own=REF.findall(get(c,'expr'))[0]
                    ref=REF.findall(get(e,'expr'))[0]
                    if own!=ref:
                        o=ents.get(own); r=ents.get(ref)
                        out.append((p,meta[p]['context'],meta[p].get('lang',meta[p].get('dependence')),label(ents,own),'marker' if has_marker(ents,own,set()) else 'NO-marker',label(ents,ref),'marker' if has_marker(ents,ref,set()) else 'NO-marker'))
import collections
agg=collections.defaultdict(set)
for x in out:
    agg[(x[1],x[3],x[4],x[5],x[6])].add(x[2]+':'+x[0])
for k,v in sorted(agg.items()):
    print(k, len(v), sorted(v)[:3])
