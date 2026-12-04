# audit C-b item 13, second scan: every quantified row `forall k: Int :: { ... } (LO <= k) && (k < HI)` of a file holding the marker whose bounds carry no marker (literal or a temp bound to 7777)
import re,collections,os,glob
M='/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/il/m/out/'
tmpl=collections.Counter(); ex={}; n=0
for f in sorted(glob.glob(M+'*.vpr')):
    txt=open(f).read()
    if '7777' not in txt: continue
    temps=set(re.findall(r'(t__\d+) := 7777\b',txt))
    for ln in txt.split('\n'):
        for m in re.finditer(r'forall k: Int(?:, [jl]: Int)* :: \{[^}]*\}(?: \{[^}]*\})* \(+(.{0,160})',ln):
            b=m.group(1)
            if '7777' in b or any(re.search(r'\b'+t+r'\b',b) for t in temps): continue
            n+=1
            t=re.sub(r'\b\w+__\d+\b','v',b); t=re.sub(r'\d+','N',t)
            t=t[:110]
            tmpl[t]+=1; ex.setdefault(t,os.path.basename(f))
print('unmarked quantified rows',n,'templates',len(tmpl))
for t,c in tmpl.most_common():
    print(c,ex[t],'|',t)
