#!/usr/bin/env python3
"""Step 3: compiler options that act like a switch: macro changes (standard TU) and the stage-2 rows."""
import json, concurrent.futures as cf, subprocess, sys
from common import *
OPTS = ["-fno-exceptions","-fno-rtti","-fshort-wchar","-funsigned-char","-fsigned-char","-fshort-enums","-fpack-struct","-fpack-struct=8",
 "-fopenmp","-pthread","-ffreestanding","-U_GNU_SOURCE","-m32","-mx32","-mlong-double-64","-mlong-double-128","-fno-char8_t",
 "-fno-sized-deallocation","-fno-aligned-new","-fno-threadsafe-statics","-fabi-version=17","-fclang-abi-compat=17","-O2","-std=gnu++20",
 "-fms-extensions","-fshort-wchar -funsigned-char","-fstrict-flex-arrays=3","-fsanitize=address","-march=x86-64-v3","-mavx512f"]
def one(item):
    reader, opt = item
    _, cmd = READERS[reader]
    f = opt.split()
    b = preprocess(cmd, [], STDTU); r = preprocess(cmd, f, STDTU)
    rec = {"reader":reader,"label":opt,"flags":f}
    if r["rc"] != 0:
        rec["preprocess_error"] = r["err"]; return rec, False
    names = set(b["macros"])|set(r["macros"])
    ch = {k:(b["macros"].get(k), r["macros"].get(k)) for k in names if b["macros"].get(k)!=r["macros"].get(k)}
    rec["nmacros"]=len(ch); rec["macros"]=dict(sorted(ch.items())[:40]); rec["code_differs"]=b["code"]!=r["code"]
    return rec, True
items = [(r,o) for r in READERS for o in OPTS]
with cf.ThreadPoolExecutor(10) as pool:
    res = list(pool.map(one, items))
json.dump([r for r,_ in res], open(OUT/"opts_macros.json","w"))
json.dump([{"reader":r["reader"],"label":r["label"],"flags":r["flags"]} for r,ok in res if ok], open(OUT/"opts_todo.json","w"))
print("preprocess errors:", [(r["reader"],r["label"],r["preprocess_error"][:1]) for r,ok in res if not ok])
