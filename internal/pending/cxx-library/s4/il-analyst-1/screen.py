#!/usr/bin/env python3
"""Screen: each name x value x reader by the preprocessed text of every standard header plus the library's ext headers."""
import json, os, concurrent.futures as cf, sys, time, collections, multiprocessing
from pathlib import Path
from common import *
cand = json.loads((OUT/"cand.json").read_text())
LIBDIR = {"libstdc++-16":["/usr/include/c++/16","/usr/include/x86_64-linux-gnu/c++/16"],
          "libstdc++-15":["/usr/include/c++/15","/usr/include/x86_64-linux-gnu/c++/15"],
          "libc++-21":["/usr/lib/llvm-21/include/c++/v1"]}
def ext_headers(lib, cmd):
    hs=[]
    for d in LIBDIR[lib]:
        for sub in ("ext","experimental","parallel","tr1","tr2","debug","bits/stdc++.h"):
            p=Path(d)/sub
            if p.is_dir():
                hs+=[str(f.relative_to(d)) for f in sorted(p.rglob("*")) if f.is_file() and not f.name.endswith((".tcc","__config","module.modulemap",".py"))]
    def ok(hl):
        return run(cmd+["-fsyntax-only"], STDTU+"".join("#include <%s>\n"%h for h in hl)).returncode==0
    with cf.ThreadPoolExecutor(10) as pool:
        good=[h for h,g in zip(hs,pool.map(ok,[[h] for h in hs])) if g]
    keep=[]
    def add(hl):
        if not hl: return
        if ok(keep+hl): keep.extend(hl); return
        if len(hl)>1:
            add(hl[:len(hl)//2]); add(hl[len(hl)//2:])
    add(good)
    tu=STDTU+"".join("#include <%s>\n"%h for h in keep)
    return keep, tu, [h for h in hs if h not in keep]
def values(info):
    v=[("=1",["-D{n}"]),("=0",["-D{n}=0"]),("empty",["-D{n}="])]
    for c in info["compared"]:
        if c not in ("0","1"): v.append(("="+c,["-D{n}="+c]))
    return v

G = {}
def one(item):
    (n,label),flags=item
    cmd,tu,reader,base,base_std,pre,base_out=G["cmd"],G["tu"],G["reader"],G["base"],G["base_std"],G["pre"],G["base_out"]
    p=raw(cmd,flags,tu)
    rec={"name":n,"value":label,"reader":reader,"predefined":n in pre,"default":base["macros"].get(n)}
    if p.returncode==0 and strip(p.stdout,n)==strip(base_out,n): return None
    r=preprocess(cmd,flags,tu,p)
    if r["rc"]!=0: rec.update(kind="preprocess-error",err=r["err"]); return rec
    diffs=[]
    if r["code"]!=base["code"]:
        s=preprocess(cmd,flags,STDTU)
        rec["std_differs"]=s["rc"]!=0 or s["code"]!=base_std["code"]
        a,b=collections.Counter(base["code"]),collections.Counter(r["code"])
        rec["ndiff"]=sum((a-b).values())+sum((b-a).values()); rec["sample"]=["-"+x[:150] for x in list(a-b)[:5]]+["+"+x[:150] for x in list(b-a)[:5]]
        diffs.append("code")
    names=set(base["macros"])|set(r["macros"])
    ch={k:(base["macros"].get(k),r["macros"].get(k)) for k in names if k!=n and base["macros"].get(k)!=r["macros"].get(k)}
    if ch:
        pub={k:v for k,v in ch.items() if not k.startswith("_") or k.startswith("__cpp_")}
        rec["public"]=dict(sorted(pub.items())[:12]); rec["npublic"]=len(pub)
        rec["reserved"]=dict(sorted((k,v) for k,v in ch.items() if k not in pub)[:12]); rec["nreserved"]=len(ch)-len(pub)
        if pub: diffs.append("public")
    if not diffs: return None
    rec["kind"]="+".join(diffs); return rec

result=json.loads((OUT/"screen.json").read_text()) if (OUT/"screen.json").exists() else {}
extinfo=json.loads((OUT/"extinfo.json").read_text()) if (OUT/"extinfo.json").exists() else {}
for reader,(lib,cmd) in READERS.items():
    if reader in result: continue
    t0=time.time()
    keep,tu,left=ext_headers(lib,cmd)
    extinfo[reader]={"ext_included":keep,"ext_left_out":left}
    (OUT/("tu_%s.cpp"%reader.replace("/","_"))).write_text(tu)
    bp=raw(cmd,[],tu)
    base=preprocess(cmd,[],tu,bp); base_std=preprocess(cmd,[],STDTU)
    assert base["rc"]==0, base
    pre=preprocess(cmd,[], "")["macros"]
    jobs={}
    for n,info in cand[lib].items():
        for label,flags in values(info):
            jobs[(n,label)]=[f.format(n=n) for f in flags]
        if n in pre: jobs[(n,"-U")]=["-U"+n]
    G.update(cmd=cmd,tu=tu,reader=reader,base=base,base_std=base_std,pre=pre,base_out=bp.stdout)
    print(reader,"jobs",len(jobs),"ext",len(keep),"left",len(left),"setup secs",int(time.time()-t0),flush=True)
    with cf.ProcessPoolExecutor(10, mp_context=multiprocessing.get_context("fork")) as pool:
        out=[x for x in pool.map(one,jobs.items(),chunksize=4) if x]
    result[reader]=out
    (OUT/"screen.json").write_text(json.dumps(result,indent=0))
    (OUT/"extinfo.json").write_text(json.dumps(extinfo,indent=0))
    print(reader,"differing",len(out),"names",len({x["name"] for x in out}),"secs",int(time.time()-t0),flush=True)
