import json, os, re, collections, sys
S="/tmp/claude-1000/s/789491148413/scratchpad/spike/"; W="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/"; R={}
for f in ("g-box1.jsonl","gb.jsonl","gl.jsonl","gt.jsonl","tp.jsonl"):
    if os.path.exists(S+f):
        for l in open(S+f):
            if l.startswith("{"): r=json.loads(l); R[os.path.basename(r["f"])]=(r["v"],r["s"],f,r["e"])
want=len(open(S+"gb.list").read().split())+len(open(S+"gl.list").read().split()); cnt=collections.Counter(); ratio=[]; bt=gt=0
for n,(v,s,f,e) in sorted(R.items()):
    if ".g0." not in n: continue
    t=W+re.sub(r"(\.c|\.cpp)(\.c23|\.c\+\+20|\.cpp)?\.g0\.vpr$",r"\1",n.replace("~","/")); T=open(t).read(); ver="// expect: verified" in T
    k=("ok verified" if v=="verified" else "BROKEN "+v) if ver else ("FLIP" if v=="verified" else "still "+v); cnt[k]+=1
    if k.startswith(("FLIP","BROKEN")) or "timeout" in v or v=="?": print(k,n)
    b=R.get(n.replace(".g0.",".base."))
    if b and b[2]==f: ratio.append((round(s/b[1],2),b[1],s,n)); bt+=b[1]; gt+=s
print(dict(cnt),"results",len(R)); print("pairs",len(ratio),"base s",round(bt),"deep s",round(gt),"ratio",round(gt/max(bt,1),2)); [print("  ",*x) for x in sorted(ratio,reverse=True)[:8]]
print("slowest deep:",[(n[-50:],x[1]) for n,x in sorted(R.items(),key=lambda x:-x[1][1]) if ".g0." in n][:6])
