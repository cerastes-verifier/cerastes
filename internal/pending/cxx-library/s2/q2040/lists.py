#!/usr/bin/env python3
"""Step 10: the lists.  From table.tsv:
  names-C.tsv, names-cpp.tsv  the candidates for the refused list per language: kinds 1a or 2 in some pair of that language,
                              not yet on config_macros.cpp, not a name of record 0083 item 10 (cerastes.h's, vlibc's),
                              without the names in ORDINARY (which ordinary programs write);
  names-ordinary.tsv          those names;
  names-presence.tsv          kind 1b only (both sides define it, after other headers).
Then work/names.tsv and work/reach.tsv for the scan of the tests (scan.py, scanf.py)."""
import collections, pickle, re
from common import *

ORDINARY = set("""static_assert thread_local noreturn alignof alignas unreachable NULL offsetof va_start va_arg va_copy va_end
bool true false FLT_ROUNDS FLT_EVAL_METHOD BITINT_MAXWIDTH ATOMIC_CHAR8_T_LOCK_FREE""".split())
ORDINARY_RE = re.compile(r"atomic_|kill_dependency$|__cpp_")

rows = [l.rstrip("\n").split("\t") for l in open(ME / "table.tsv")][1:]


def lang_kinds(kinds, lang):
    out = set()
    for k, tags in re.findall(r"(\w+)\[([^\]]*)\]", kinds):
        if any(t.startswith("C/") == (lang == "C") for t in tags.split(",")):
            out.add(k)
    return out


lists = collections.defaultdict(list)
for name, kinds, listed, cls, headers, who in rows:
    if listed or cls == "item10":
        continue
    for lang in ("C", "cpp"):
        k = lang_kinds(kinds, lang)
        line = f"{name}\t{cls}\t{kinds}\t{headers}"
        if k & {"1a", "2"}:
            lists["ordinary" if name in ORDINARY else f"{lang}"].append(line)
        elif "1b" in k:
            lists["presence"].append(line)
for key, ls in sorted(lists.items()):
    ls = sorted(set(ls))
    (ME / f"names-{key}.tsv").write_text("".join(x + "\n" for x in ls))
    c = collections.Counter(x.split("\t")[1] for x in ls)
    print(f"names-{key}.tsv", len(ls), dict(c))

cand = {x.split("\t")[0] for key in ("C", "cpp") for x in lists[key]}
(WORK / "names.tsv").write_text("".join(f"{n}\tcandidate\n" for n in sorted(cand)))
reach = collections.defaultdict(set)
for pair in PAIRS:
    p = WORK / f"reps-{pair[0]}-{pair[1]}.pickle"
    for n, fc, cc, us in pickle.loads(p.read_bytes()):
        if n in cand:
            continue
        inside = {m for cl in (fc, cc) for m, _ in cl if m != n and m in cand}
        if inside:
            reach[n] |= inside
(WORK / "reach.tsv").write_text("".join(f"{n}\t{','.join(sorted(s))}\n" for n, s in sorted(reach.items())))
print("candidates", len(cand), "macros that reach a candidate", len(reach))
