import json, os, re, collections
S="/tmp/claude-1000/s/789491148413/scratchpad/spike/"; W="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/"; B=W+"build/m4.7/s7/base/vpr/"; R={}
for f in ("g-box1.jsonl","gb.jsonl","gl.jsonl","gt.jsonl","tp.jsonl"):
    if os.path.exists(S+f):
        for l in open(S+f):
            if l.startswith("{"): r=json.loads(l); R.setdefault(os.path.basename(r["f"]),r)
c=collections.Counter()
for n,r in sorted(R.items()):
    if ".g0." not in n: continue
    rel=n.replace(".g0.vpr",".vpr").replace("~","/"); T=open(W+re.sub(r"(\.c|\.cpp)(\.c23|\.c\+\+20)?\.vpr$",r"\1",rel)).read()
    exp={(a,int(b)) for a,b in re.findall(r"^// expect: error (\S+) @ L(\d+)",T,re.M)}
    if not exp: continue
    mp=collections.defaultdict(list)
    for l in open(B+rel+".map"):
        q=l.rstrip("\n").split("\t"); mp[int(q[0])].append((q[2],int(q[4])))
    ln=open(S+"g/"+n+".lines").read().split("\n"); new=open(S+"g/"+n).read().split("\n"); old=open(B+rel).read().split("\n"); got=set(); nest=0
    for k,m in r["e"]:
        o=int(ln[k-1]); hit=[x for x in mp[o] if x in exp]; got.add(hit[0] if hit else (mp[o] or [("?",o)])[0]); nest+=new[k-1].strip()!=old[o-1].strip()
    k="verified (flip)" if r["v"]=="verified" else "same errors" if got==exp else "DIFFERENT"; c[k]+=1; c["reported in a nested row"]+=nest
    if k=="DIFFERENT" or nest: print(k,rel,sorted(exp),sorted(got),"nested",nest)
print(dict(c))
