#!/usr/bin/env python3
"""Between the screen and stage 2: hash each differing variant (same hash = same program), compile the standard TU, drop
include guards and compiler predefines into their own classes. Writes prep.json and todo.json."""
import json, hashlib, concurrent.futures as cf, re, multiprocessing
from common import *
S = json.loads((OUT/"screen.json").read_text())
guards = json.loads((OUT/"guards.json").read_text())
def flags_of(x):
    n, v = x["name"], x["value"]
    return {"=1":["-D"+n], "=0":["-D%s=0"%n], "empty":["-D%s="%n], "-U":["-U"+n]}.get(v, ["-D%s%s"%(n, v)])
G = {}
def one(x):
    reader = x["reader"]; lib, cmd = READERS[reader]; f = flags_of(x); n = x["name"]
    x = dict(x); x["flags"] = f
    x["cls"] = ("predefine" if x["predefined"] else "guard" if n in guards[lib] else "name")
    if x["kind"] == "preprocess-error": x["compiles"] = False; return x
    p = raw(cmd, f, G[reader])
    x["hash"] = hashlib.sha1(strip(p.stdout, n).encode()).hexdigest()[:16]
    q = run(cmd+f+["-fsyntax-only"], STDTU)
    x["compiles"] = q.returncode == 0
    if q.returncode != 0: x["err"] = [l[:160] for l in q.stderr.split("\n") if "error" in l][:2]
    return x
out = []
for reader, items in S.items():
    G[reader] = (OUT/("tu_%s.cpp" % reader.replace("/","_"))).read_text()
with cf.ProcessPoolExecutor(10, mp_context=multiprocessing.get_context("fork")) as pool:
    for reader, items in S.items():
        out += list(pool.map(one, items, chunksize=2))
(OUT/"prep.json").write_text(json.dumps(out))
todo, seen = [], set()
for x in out:
    if x["cls"] != "name" or not x["compiles"] or x.get("std_differs") is False and "public" not in x["kind"]: continue
    if "code" not in x["kind"]: continue
    key = (x["reader"], x["name"], x["hash"])
    if key in seen: continue
    seen.add(key)
    todo.append({"reader":x["reader"], "name":x["name"], "label":x["value"], "hash":x["hash"], "flags":x["flags"]})
(OUT/"todo.json").write_text(json.dumps(todo))
import collections
print("variants", len(out), "todo", len(todo), "todo names", len({t["name"] for t in todo}), collections.Counter(t["reader"] for t in todo))
