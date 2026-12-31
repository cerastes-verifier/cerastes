#!/usr/bin/env python3
"""Aggregate stage2.json: one line per name: what changes per reader/value."""
import json, collections, sys
from common import *
S=json.loads((OUT/"stage2.json").read_text())
P=json.loads((OUT/"prep.json").read_text())
def effects(x):
    e=[]
    r=x["rows"]
    if r["nchanged"]: e.append("rows=%d"%r["nchanged"])
    if r["nbroken"] or r["nerrors"]: e.append("broken=%d/%d"%(r["nbroken"],r["nerrors"]))
    m=x["mangled"]
    if "error" in m: e.append("mangle-err")
    elif m["n"]: e.append("mangled=%d"%m["n"])
    l=x["layouts"]
    if "error" in l: e.append("layout-err")
    else:
        if l["nchanged"]: e.append("layout=%d"%l["nchanged"])
        if l["ngone"] or l["nnew"]: e.append("classes-%d+%d"%(l["ngone"],l["nnew"]))
    return e
by=collections.defaultdict(list)
for x in S: by[x["name"]].append(x)
if __name__=="__main__":
    mode=sys.argv[1] if len(sys.argv)>1 else "all"
    hit={}; quiet=[]
    for n,v in sorted(by.items()):
        sig=collections.defaultdict(list)
        for x in v:
            e=effects(x)
            if e: sig[" ".join(e)].append(x["reader"].replace("clang/libc++21","cxx").replace("g++-","g")+":"+x["label"])
        if sig: hit[n]=sig
        else: quiet.append(n)
    print("names measured",len(by),"with effect",len(hit),"without",len(quiet))
    for n,sig in hit.items():
        rows=any("rows=" in k or "mangled=" in k or "layout=" in k for k in sig)
        if mode=="rows" and not rows: continue
        if mode=="norows" and rows: continue
        print(n, " | ".join("%s [%s]"%(k,",".join(v[:4])+("+%d"%(len(v)-4) if len(v)>4 else "")) for k,v in list(sig.items())[:5]))
