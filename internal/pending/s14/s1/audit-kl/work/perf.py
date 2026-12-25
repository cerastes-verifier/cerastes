# time of the per-file rules, the two lints alternating over the same random files of the base regeneration (which neither lint refuses)
import h, random, time, sys
B=h.load("base"); N=h.load("snap")
fs=sorted((h.S/"base/vpr").rglob("*.vpr")); random.Random(77).shuffle(fs); fs=fs[:int(sys.argv[1])]
tb=tn=0; diff=0
for i,p in enumerate(fs):
    t=p.read_text(); mp=p.with_name(p.name+".map"); m=mp.read_text() if mp.exists() else None
    for L,w in ((B,"b"),(N,"n")) if i%2 else ((N,"n"),(B,"b")):
        a=time.process_time(); r=L.lint_vpr(t,m,p.name); d=time.process_time()-a
        if w=="b": tb+=d; rb=r
        else: tn+=d; rn=r
    if rb!=rn: diff+=1; print("DIFFERENT VERDICT",p,rb[:1],rn[:1])
print(len(fs),"files: base",round(tb,1),"s, new",round(tn,1),"s, ratio",round(tn/tb,3),"different verdicts",diff)
