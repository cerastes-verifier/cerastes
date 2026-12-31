import json,sys,re
from common import *
S=json.loads((OUT/"stage2.json").read_text())
from analyze import effects
names=sys.argv[1:]
for n in names:
    seen=set()
    for x in S:
        if x["name"]!=n or not effects(x): continue
        key=x["reader"].startswith("clang/libc")
        if key in seen: continue
        seen.add(key)
        r=x["rows"]; m=x["mangled"]; l=x["layouts"]
        s="%s %s %s:"%(n,x["reader"],x["label"])
        if r["changed"]: s+=" row "+str(r["changed"][0])[:130]
        if r["broken"]: s+=" BROKEN "+str(r["broken"][0])[:110]
        if m.get("diff"): s+=" mangled "+str(m["diff"][0])[:110]
        if l.get("changed"): s+=" layout "+str((l["changed"][0][0],l["changed"][0][1][:40],l["changed"][0][2][:40]))[:150]
        if l.get("gone") or l.get("new"): s+=" gone=%s new=%s"%(str(l["gone"][:2])[:80],str(l["new"][:2])[:80])
        if "error" in l and not r["broken"]: s+=" layerr "+str(l["error"])[:100]
        print(s)
