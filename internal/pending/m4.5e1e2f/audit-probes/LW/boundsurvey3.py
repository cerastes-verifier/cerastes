#!/usr/bin/env python3
"""LW item 6: rows over a bound local, by the ROOT of the local's chain: a formal with an entry (`formal+entry`), a formal without one, a GB_ global with an entry on program_start,
a copy of a formal, another local (bound to a local), a load (`.v_ptr_`), an allocation local.  usage: boundsurvey2.py <dir>..."""
import os, re, sys, collections
B = re.compile(r"^\s+([A-Za-z_][\w$']*) := (loc\(member\(.*)$")
A = re.compile(r"^\s+([A-Za-z_][\w$']*) := (.*)$")
W = re.compile(r"cerastes:struct-types (.*)$")
def root_of(rhs):
    t = rhs
    while True:
        m = re.match(r"loc\(member\((.*)$", t)
        if m: t = m.group(1); continue
        m = re.match(r"loc\(block_of\((.*)$", t)
        if m: t = m.group(1); continue
        break
    m = re.match(r"(GB_[\w$']+)\(\)", t)
    if m: return m.group(1)
    m = re.match(r"([A-Za-z_][\w$']*)(\.v_ptr_\w+)?", t)
    if not m: return "?"
    end = t[m.end():]
    return m.group(1) + (".v_ptr" if m.group(2) else "") + ("@load" if ".v_ptr_" in t.split(",")[0] else "")
c = collections.Counter(); ex = {}
for root in sys.argv[1:]:
    for d, _ds, fs in os.walk(root):
        for f in fs:
            if not f.endswith(".vpr"): continue
            text = open(os.path.join(d, f)).read(); lines = text.split("\n")
            gbw = {}
            for l in lines:
                if l.startswith("method program_start()") and (m := W.search(l)):
                    gbw = dict(e.split("=") for e in m.group(1).split())
            head = ""; bound = {}; assigns = {}
            for i, l in enumerate(lines):
                if l.startswith("method "):
                    head = l; bound = {}; assigns = {}
                    hw = dict(e.split("=") for e in W.search(l).group(1).split()) if W.search(l) else {}
                    continue
                if (m := A.match(l)):
                    assigns.setdefault(m.group(1), []).append(m.group(2))
                if (m := B.match(l)):
                    r = root_of(m.group(2))
                    if "@load" in r or ".v_ptr" in r: kind = "load"
                    elif r.startswith("GB_"): kind = "GB+entry" if r in gbw else "GB-noentry"
                    elif r.startswith("p_") or r == "res": kind = "formal+entry" if r in hw else "formal-noentry"
                    elif len(assigns.get(r, [])) == 1 and re.fullmatch(r"p_[\w$']+", assigns[r][0]): kind = "copy+entry" if assigns[r][0] in hw else "copy-noentry"
                    elif any(a.startswith("loc(member(") for a in assigns.get(r, [])): kind = "local-bound-to-local"
                    elif any(a.startswith("alloc_") for a in assigns.get(r, [])) or r.startswith("v_"): kind = "alloc-or-var-local"
                    else: kind = "other:" + r[:12]
                    bound[m.group(1)] = kind
                    continue
                s = l.strip()
                if not bound or not s.startswith(("assert ", "exhale ", "inhale ", "assume ", "invariant ", "fold ", "unfold ")) or "forall" not in s: continue
                for t, kind in bound.items():
                    if f"block_of({t})" not in s: continue
                    kw = s.split()[0]
                    form = "pointer" if re.search(rf"offset_of\({re.escape(t)}\) \+ \d+", s) else ("from0" if re.search(r"\(0 <= k\) && \(k < \d+\)", s) else "other")
                    key = (kind, kw, form); c[key] += 1
                    ex.setdefault(key, (os.path.join(d, f).replace("build/audit-LW/", ""), i + 1, s[:150]))
for k, v in sorted(c.items()): print(v, k, ex[k])
