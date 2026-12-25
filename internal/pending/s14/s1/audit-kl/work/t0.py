import h, time
L = h.load("snap")
fs = h.files(); n=0; t0=time.time(); w=0
for p in fs:
    t=p.read_text(); m=p.with_name(p.name+".map").read_text()
    pr = L.lint_vpr(t, m, p.name)
    isw = h.words(L,t); w+=isw
    if pr: print(p.name, len(pr), pr[0][:200])
    n+=1
print(n, w, time.time()-t0)
