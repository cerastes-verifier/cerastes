#!/usr/bin/env python3
"""Spike S11: add, by hand, the one-cell place of a pointer local under the negated token ghost to a Viper file that has
a whole-block loop place for it (record 0065 item 19).  Text edit only; prints the number of places added."""
import re, sys
src = open(sys.argv[1]).read().split("\n")
out = []
RANGE = {"int": ("(-2147483648)", "2147483647"), "char": ("(-128)", "127"), "long": ("(-9223372036854775808)", "9223372036854775807")}
tk_re = re.compile(r"^(\s*)(tk_(h\d+)(__\d+)) := perm\(loc\(block_of\((\w+)\), \(-1\)\)\.tok\) > none$")
places = {}  # tag+sfx -> (B, T)
for l in src:
    m = tk_re.match(l)
    if m:
        places[m.group(3) + m.group(4)] = [m.group(5), None, m.group(2)]
for key, v in places.items():
    tag, sfx = re.match(r"(h\d+)(__\d+)", key).groups()
    for l in src:
        m = re.match(rf"^\s*kav_{tag}_0{sfx} := perm\(loc\(block_of\(\w+\), 0\)\.v_(\w+)\)$", l)
        if m:
            v[1] = m.group(1)
added = 0
for l in src:
    out.append(l)
    for key, (B, T, tk) in places.items():
        if T is None:
            continue
        tag, sfx = re.match(r"(h\d+)(__\d+)", key).groups()
        kv, kd, vs, ds = (f"{n}_{tag}{sfx}" for n in ("kv", "kd", "vs", "ds"))
        G = f"(({B} != null) && (!{tk}))"
        lo, hi = RANGE[T]
        # declarations
        if re.match(rf"^\s*var {re.escape(tk)}: Bool$", l):
            out += [f"  var {kv}: Perm", f"  var {kd}: Perm", f"  var {vs}: Int", f"  var {ds}: Bool"]
        # snapshots, after the whole place's flag amount's case split
        if re.match(rf"^\s*if \(kad_{tag}_0{sfx} > none\) \{{ \}}$", l):
            ind = re.match(r"^(\s*)", l).group(1)
            out += [f"{ind}{kv} := perm({B}.v_{T})", f"{ind}if ({kv} > none) {{ }}", f"{ind}{kd} := perm({B}.d_{T})", f"{ind}if ({kd} > none) {{ }}",
                    f"{ind}{ds} := false", f"{ind}if ({kd} > none) {{", f"{ind}  {ds} := {B}.d_{T}", f"{ind}}}",
                    f"{ind}if ({kv} > none) {{", f"{ind}  {vs} := {B}.v_{T}", f"{ind}}}"]
        # invariants, after the token value invariant
        if re.match(rf"^\s*invariant .*\(kt_{tag}{sfx} > none\)\) ==> loc\(block_of\({B}\), \(-1\)\)\.tok$", l):
            ind = re.match(r"^(\s*)", l).group(1)
            out += [f"{ind}invariant {G} ==> (acc({B}.v_{T}, {kv}) && acc({B}.d_{T}, {kd}))",
                    f"{ind}invariant ({G} && ((none < {kv}) && ({kv} < write))) ==> ({B}.v_{T} == {vs})",
                    f"{ind}invariant ({G} && ((({kv} > none) && ({kd} > none)) && {B}.d_{T})) ==> (({lo} <= {B}.v_{T}) && ({B}.v_{T} <= {hi}))",
                    f"{ind}invariant ({G} && (({kd} > none) && {ds})) ==> {B}.d_{T}"]
            added += 1
        # back-edge rows, before the liveness ending row
        if re.match(rf"^\s*if \(\(\({B} != null\) && tk_{tag}{sfx}\)\) \{{$", l) or re.match(rf"^\s*if \(\({B} != null\) && {re.escape(tk)}\) \{{$", l):
            pass
    # back edge: detect the liveness ending row of the place and put ours before it
    m = None
    for key, (B, T, tk) in places.items():
        if T is None:
            continue
        tag, sfx = re.match(r"(h\d+)(__\d+)", key).groups()
        if re.match(rf"^\s*if \(!\(.* ==> \(!\(perm\(lvloc\(block_of\({B}\)\)\.lv\) < kl_{tag}{sfx}\)\)\)\) \{{$", l):
            kv, kd, vs, ds = (f"{n}_{tag}{sfx}" for n in ("kv", "kd", "vs", "ds"))
            G = f"(({B} != null) && (!{tk}))"
            lo, hi = RANGE[T]
            ind = re.match(r"^(\s*)", l).group(1)
            last = out.pop()
            out += [f"{ind}if (!({G} ==> (!((perm({B}.v_{T}) < {kv}) || (perm({B}.d_{T}) < {kd}))))) {{", f"{ind}  assert false", f"{ind}}}",
                    f"{ind}assert ({G} && (({kd} > none) && {ds})) ==> {B}.d_{T}",
                    f"{ind}assert ({G} && ((none < {kv}) && ({kv} < write))) ==> ({B}.v_{T} == {vs})",
                    f"{ind}assert ({G} && ((({kv} > none) && ({kd} > none)) && {B}.d_{T})) ==> (({lo} <= {B}.v_{T}) && ({B}.v_{T} <= {hi}))", last]
open(sys.argv[2], "w").write("\n".join(out))
print(f"{sys.argv[1]}: {added} place(s) added: " + ", ".join(f"{k}:{v[0]}:{v[1]}" for k, v in places.items()))
