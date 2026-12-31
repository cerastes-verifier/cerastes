#!/usr/bin/env python3
"""switches.tsv: one row a name and library (family-major)."""
import json, collections, re
from common import *
from analyze import effects
load=lambda f: json.loads((OUT/f).read_text())
S=load("stage2.json"); SP=load("stage2_pred.json"); P=load("prep.json"); F=load("forms.json")
LINE=set(re.findall(r"U\((\w+)\)", (OUT/"line.log").read_text())) 
exec(re.search(r'^STDCXX = .*?(?=^def line)', (OUT/"line.py").read_text(), re.S|re.M).group(0))
INLINE={"libstdc++":set(STDCXX)|{"_GLIBCXX_USE_CXX11_ABI"},"libc++":set(LIBCXX)|{"_LIBCPP_ABI_VERSION"}}
pre={t["name"] for t in SP}
def cls(n):
    if n in pre or any(x["name"]==n and x["cls"]=="predefine" for x in P): return "compiler-predefine"
    if n.startswith(("_LIBCPP_ABI","_LIBCPP_DEPRECATED_ABI")) or n in ("_GLIBCXX_USE_CXX11_ABI","_GLIBCXX_DEBUG","_GLIBCXX_DEBUG_PEDANTIC","_GLIBCXX_PARALLEL"): return "abi-switch"
    if n.startswith(("_GLIBCXX_ASSERTIONS","_LIBCPP_HARDENING","_LIBCPP_ENABLE","_LIBCPP_DISABLE","_LIBCPP_REMOVE","_GLIBCXX_CONCEPT","_GLIBCXX_PARALLEL","_GLIBCXX_SANITIZE")): return "user-option"
    if n.startswith(("__cpp_","__glibcxx_")): return "feature-test"
    if n.startswith(("_GLIBCXX","_GTHREAD","_PSTL","_LIBCPP","GTHR","PSTL")): return "library-internal"
    return "platform-or-system"
def libof(r): return READERS[r][0]
rows=collections.defaultdict(list)
for x in S+SP:
    if effects(x): rows[(x["name"],libof(x["reader"]))].append(x)
for n in STDCXX:
    for l in ("libstdc++-16","libstdc++-15"): rows.setdefault((n,l),[])
rows.setdefault(("_GLIBCXX_USE_CXX11_ABI","libstdc++-16"),[])
for n in LIBCXX+["_LIBCPP_ABI_VERSION"]: rows.setdefault((n,"libc++-21"),[])
def example(v):
    for x in v:
        r=x["rows"]
        if r["changed"]: a=r["changed"][0]; return "%s: %s -> %s (%s)"%(a[0],a[1],a[2],x["label"])
    for x in v:
        if x["mangled"].get("diff"): a=x["mangled"]["diff"][0]; return "mangled f(%s): %s -> %s (%s)"%(a[0],a[1],a[2],x["label"])
    for x in v:
        l=x["layouts"]
        if l.get("changed"): a=l["changed"][0]; return "layout of %s changes (%s)"%(a[0][:60],x["label"])
    for x in v:
        if x["rows"]["broken"]: a=x["rows"]["broken"][0]; return "does not compile: %s: %s (%s)"%(a[0],a[1][:70],x["label"])
    for x in v:
        l=x["layouts"]
        if l.get("new"): return "new class %s (%s)"%(l["new"][0][:60],x["label"])
        if l.get("gone"): return "class gone %s (%s)"%(l["gone"][0][:60],x["label"])
    return ""
def what(v):
    k=collections.OrderedDict()
    for x in v:
        if x["rows"]["nchanged"]: k["values/sizes"]=max(k.get("values/sizes",0),x["rows"]["nchanged"])
        if x["rows"]["nbroken"] or x["rows"]["nerrors"]: k["rows-fail-to-compile"]=1
        if x["mangled"].get("n"): k["mangled-names"]=x["mangled"]["n"]
        l=x["layouts"]
        if l.get("nchanged") or l.get("ngone") or l.get("nnew"): k["class-layouts-or-set"]=1
    return "; ".join("%s=%s"%(a,b) if a in("values/sizes","mangled-names") else a for a,b in k.items())
pub=collections.defaultdict(set)
for x in P:
    if x.get("npublic"): pub[(x["name"],READERS[x["reader"]][0])]|=set(x["public"])
for k in pub:
    if not (k[0].startswith("__") and k[0] in pre): rows.setdefault(k,[])
out=["name\tlibrary\tclass\tchanges\texample\tline form\tdefault build\tswitch refused by line\tin recommended line\tpublic macros changed"]
for (n,lib),v in sorted(rows.items(), key=lambda kv:(cls(kv[0][0]),kv[0][1],kv[0][0])):
    fs=[r for r in F if r["name"]==n and libof(r["reader"])==lib]
    fam=lib.rsplit("-",1)[0]
    if n in ("_GLIBCXX_USE_CXX11_ABI","_LIBCPP_ABI_VERSION"): form="value == 1"; default="defined 1"
    elif n in INLINE[fam]: form="spelled U(%s)"%n; default="undefined"
    elif fs: 
        f=fs[0]; form=f["form"]+("" if f["pre"]=="cstddef" else " (needs the defining header)")
        default="undefined" if f["default"] is None else "defined %s"%f["default"][:40]
        if any(r["default_bad"] for r in fs): default+="; line fails in "+",".join(sorted({m for r in fs for m in r["default_bad"]}))
    else: form="not tested"; default="compiler predefine or not tested"
    if fs:
        res=[s for r in fs for s in r["switch"].values()]
        refused="yes" if res and all(s=="line" for s in res) else "yes (some by another error)" if res and "PASSES" not in res else "NO: the line passes" if res else "-"
        if any(r.get("fe_default")=="line" for r in fs): default+="; set in cerastes front end"
    else: refused="yes" if n in INLINE[fam] and n!="_LIBCPP_ABI_VERSION" else "-"
    if n=="_LIBCPP_ABI_VERSION": refused="-D has no effect (config_site redefines it)"
    ch=what(v) or ("none: -D is overridden by __config_site" if n=="_LIBCPP_ABI_VERSION" else "public macros only" if (n,lib) in pub and n not in INLINE[fam] else "none seen by rows, names, layouts; preprocessed code differs")
    out.append("\t".join([n,lib,cls(n),ch,example(v),form,default,refused,"yes" if n in INLINE[fam] else "no", ",".join(sorted(pub.get((n,lib),[]))[:5])]).replace("\n"," "))
(OUT/"switches.tsv").write_text("\n".join(out)+"\n")
print(len(out)-1, collections.Counter(l.split("\t")[2] for l in out[1:]), collections.Counter(l.split("\t")[8] for l in out[1:]))
