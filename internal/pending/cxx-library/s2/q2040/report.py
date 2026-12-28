#!/usr/bin/env python3
"""Step 7: the table of names, from agg.pickle.  -> table.tsv (every name of kinds 1 and 2) and summary on stdout.
Kinds: 1a = never defined by one side of the pair anywhere it was compared; 1b = both define it, but not after the same
headers (presence); 2 = both define it at one unit with another value or type; (text = defined by both, expansion differs, no
value or type could be computed: function-like and non-expression macros)."""
import collections, pickle, re, sys
from common import *

CFG = dict(re.findall(r'^\s*\{"([A-Za-z_0-9]+)", ([A-Z])\},', Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/src/backend/config_macros.cpp").read_text(), re.M))
T = pickle.loads((WORK / "agg.pickle").read_bytes())
DEFINED_BOTH = {"same", "agree-textdiff", "value", "type", "type+value", "text", "text-error"}
TAG = {("fe.c", "gcc16.c"): "C/gcc16", ("fe.c", "gcc15.c"): "C/gcc15", ("fe.c", "clang.c"): "C/clang",
       ("fe.s16", "gxx.s16"): "C++16/g++16", ("fe.s16", "clang.s16"): "C++16/clang",
       ("fe.s15", "gxx.s15"): "C++15/g++15", ("fe.s15", "clang.s15"): "C++15/clang",
       ("fe.libcxx", "clang.libcxx"): "libc++/clang"}
INTR_H = re.compile(r"(intrin|mm3dnow|^mm_malloc|^arm_|^riscv|^hexagon|^hvx|^altivec|^wasm|^opencl|^ppc_|^cuda|^__clang_|^velintrin|"
                    r"^s390|^htm|^vecintrin|^larch|^lasx|^lsx|^msa|^sifive|^andes|^amx|^avx|^sse|^x86gpr|^immintrin|^x86intrin|^cpuid)")
TESTED = re.compile(r"(.*_is_defined$|.*_are_defined$|__STDC_|__cpp_|__SIZEOF_|.*_TYPE__$|__.*_MAX__$|__.*_MIN__$|__.*_WIDTH__$|__GNUC|__GNUG|__clang|__VERSION__|__need_|"
                    r"_?_?(SIZE|PTRDIFF|WCHAR|SIZET|SSIZE|NULLPTR|WINT|VA_LIST|MAX_ALIGN)_?T|_[A-Z0-9_]+_H_*$|__[A-Z0-9_]+_H_*$|_Pragma|"
                    r"__has|__is_|__building|__cplusplus|__FILE|__STDARG|__STDDEF|__STDBOOL|__FLT|__DBL|__LDBL|__INT|__UINT|"
                    r"__CHAR|__ATOMIC|__BYTE_ORDER|__ORDER_|__ELF__|__x86|__amd64|__linux|__unix|_GLIBCXX|_LIBCPP)")


def klass(n, headers):
    if re.match(r"(?i)(cerastes_|vlibc_|__cerastes__)", n):
        return "item10"
    if n.startswith("_mm") or n.startswith("_MM") or n.startswith("_m_") or (headers and all(INTR_H.search(h) for h in headers)
                                                                        and n.startswith("_") and not TESTED.match(n)):
        return "intrinsic-internal"
    if not n.startswith("_"):
        return "public"
    if TESTED.match(n):
        return "reserved-testable"
    return "reserved-internal"


def head_of(units):
    if any(u[0] == "" for u in units):
        return "predefined" if ("", "") in units else "after a prefix only", []
    hs = sorted({u[0] for u in units if u[1] == ""}) or sorted({u[0] for u in units})
    txt = ",".join(hs[:3]) + (f" (+{len(hs) - 3})" if len(hs) > 3 else "")
    return txt, hs


def names():
    out = []
    for n, d in sorted(T.items()):
        kinds, who, units = collections.defaultdict(list), [], set()
        for pair, st in d.items():
            tag = TAG[pair]
            both = DEFINED_BOTH & st.keys()
            for side in ("fe", "cc"):
                if side in st:
                    k = "1b" if both else "1a"
                    kinds[k].append(tag)
                    who.append(f"{tag}:only-{'front-end' if side == 'fe' else 'compiler'}")
                    units |= st[side]["units"]
            for s in ("value", "type", "type+value", "text", "text-error"):
                if s in st:
                    k = "2" if s.startswith(("value", "type")) else "text"
                    kinds[k].append(tag)
                    r = st[s]["rec"]
                    if k == "2":
                        who.append(f"{tag}:{s} fe={short(r['xf'])} cc={short(r['xc'])}")
                    else:
                        who.append(f"{tag}:{s}")
                    units |= st[s]["units"]
        if not kinds:
            continue
        htxt, hs = head_of(units)
        out.append(dict(name=n, kinds={k: v for k, v in kinds.items()}, who=who, headers=htxt, hs=hs,
                        listed=CFG.get(n, ""), cls=klass(n, hs)))
    return out


def short(x):
    s = str(x)
    return s if len(s) <= 40 else s[:37] + "..."


def main():
    N = names()
    with open(ME / "table.tsv", "w") as f:
        f.write("name\tkinds\tlisted_group\tclass\theaders\twho\n")
        for r in N:
            k = " ".join(f"{k}[{','.join(v)}]" for k, v in sorted(r["kinds"].items()))
            f.write(f"{r['name']}\t{k}\t{r['listed']}\t{r['cls']}\t{r['headers']}\t{' | '.join(r['who'])}\n")

    def primary(r):
        for k in ("2", "1a", "1b", "text"):
            if k in r["kinds"]:
                return k

    for lang, sel in (("C", lambda t: t.startswith("C/")), ("C++", lambda t: not t.startswith("C/"))):
        c, cl = collections.Counter(), collections.Counter()
        for r in N:
            ks = [k for k in ("2", "1a", "1b", "text") if any(sel(t) for t in r["kinds"].get(k, []))]
            if ks:
                c[(ks[0], "listed" if r["listed"] else "unlisted")] += 1
                cl[(ks[0], r["cls"], bool(r["listed"]))] += 1
        print(lang, dict(sorted(c.items())))
        for k, v in sorted(cl.items()):
            print("    ", k, v)
    print("total names in table", len(N))


if __name__ == "__main__":
    main()
