#!/usr/bin/env python3
"""The paste rule with exemption (iv) against gcc's preprocessing: the generator of Audit X3 (fuzz_x.py, from counsel's) with what
(iv) rests on: calls written whole beside the listed name in the text and in replacement lists, X-macro tables with several rows,
pasting macros that take only some of their parameters, a name in an argument that is or is not pasted, macros that give a comma,
a `(` or a `)`, a macro expanded in its own argument, object-like names that stand for function-like ones.
A leak: gcc's tokens differ between two spellings of the listed names by more than the spelling.
usage: fuzz_g.py <cerastes-fuzz> <dir> <N> <seed> [jobs] [--no-unbalanced]"""
import os
import random
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

BIN, T, N, seed = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
JOBS = int(sys.argv[5]) if len(sys.argv) > 5 else 4
NOUNB = "--no-unbalanced" in sys.argv
# the rule without (iv), to count what (iv) accepts
OLD = os.environ.get("FUZZ_OLD", "")

# name -> number of arguments (0: object-like)
FIXED = {
    "G": ("#define G(a, b) a ## b", 2), "H": ("#define H(a) 3 ## a", 1), "K": ("#define K(a, b) a b ## 0", 2),
    "G2": ("#define G2(a, b) G(a, b)", 2), "I": ("#define I(a) a", 1), "V": ("#define V(...) __VA_ARGS__", 1),
    "VO": ("#define VO(a, ...) a __VA_OPT__(G2(a, 0))", 2), "OG": ("#define OG G", 2), "OG2": ("#define OG2 G2", 2),
    "VP": ("#define VP(a, ...) __VA_OPT__(a ## 0) a", 2), "D3": ("#define D3(a, b) a %:%: b", 2),
    "MX": ("#define MX SHRT_MAX", 0), "PO": ("#define PO 1 ## 2", 0), "CM": ("#define CM ,", 0),
    "P1": ("#define P1(a, b) a ## 0 b", 2), "P2": ("#define P2(a, b) b 0 ## a", 2), "P3": ("#define P3(a, b, c) a ## 0 b c", 3),
    "P4": ("#define P4(a, ...) a ## 0 __VA_ARGS__", 2), "P5": ("#define P5(a, ...) a __VA_ARGS__ ## 0", 2),
    "S1": ("#define S1(a, b) b", 2), "E1": ("#define E1(x) I(x)", 1), "R1": ("#define R1(a, b) b a", 2),
    "RD": ("#define RD(y) G2(y, 0) SHRT_MAX", 1), "RD2": ("#define RD2(y) H(1) y SHRT_MAX", 1),
    "BS": ("#define BS(y) SHRT_MAX G(1, 2) y", 1), "BT": ("#define BT(y) P1(1, y) SHRT_MAX", 1),
    "DE": ("#define DE()", 0), "DE2": ("#define DE2()", 0), "DF": ("#define DF(x) x DE2()", 1), "CA": ("#define CA 1, 2", 0), "CB": ("#define CB SHRT_MAX, 2", 0),
    "PK": ("#define PK() G2", 0), "PK1": ("#define PK1(a) G2", 1), "ON": ("#define ON I", 1), "RC": ("#define RC(x) G2(x, 0) assert DE() (1)", 1),
    "Z": ("#define Z", 0), "W": ("#define W(n, v) n v", 2), "Y": ("#define Y(n, v) v n", 2),
    "Q1": ("#define Q1 P1", 2), "Q2": ("#define Q2 P2", 2),
}
UNBALANCED = {"LP": ("#define LP (", 0), "RP": ("#define RP )", 0), "OP": ("#define OP G2(", 0)}
if not NOUNB:
    FIXED.update(UNBALANCED)
TABLES = {
    "T2": "#define T2(X) X(1, SHRT_MAX) X(SHRT_MAX, 2)",
    "T3": "#define T3(X) X(SHRT_MAX, 1, a) X(2, SHRT_MAX, b)",
    "T4": "#define T4(X) X(a, SHRT_MAX) X(b, 7) SHRT_MAX",
    "T5": "#define T5(X) X (1 CM SHRT_MAX) X (SHRT_MAX CM SHRT_MAX, 3)",
    "T7": "#define T7(X) I(X(CA, SHRT_MAX))", "T8": "#define T8(X) I(X(SHRT_MAX, CA)) V(X(CB))",
    "T6": "#define T6(X) X(MX, SHRT_MAX) X(SHRT_MAX MX, SHRT_MAX)",
}
ROWF = ["G", "K", "G2", "P1", "P2", "S1", "R1", "P4", "P5", "VO", "VP", "D3"]


def gen(r):
    names = ["M%d" % i for i in range(r.randint(2, 5))]
    kinds = {n: k for n, (_, k) in FIXED.items()}
    kinds.update({"assert": 1, "INT64_C": 1})
    for n in names:
        kinds[n] = r.choice([0, 1, 1, 2])
    used = set(r.sample(sorted(FIXED), r.randint(7, 14)))
    if "OP" in used:
        used.add("G2")
    for n, needs in (("G2", ["G"]), ("VO", ["G2", "G"]), ("OG", ["G"]), ("OG2", ["G2", "G"]), ("E1", ["I"]),
                     ("RD", ["G2", "G"]), ("RD2", ["H"]), ("BS", ["G"]), ("BT", ["P1"]), ("Q1", ["P1"]), ("Q2", ["P2"]), ("DF", ["DE2","DE"]), ("PK", ["G2","G"]), ("PK1", ["G2","G"]), ("ON", ["I"]), ("RC", ["DE","G2","G"])):
        if n in used:
            used.update(needs)
    lines = [FIXED[n][0] for n in FIXED if n in used]
    tables = r.sample(sorted(TABLES), r.randint(0, 2))
    if "T5" in tables:
        used.add("CM")
    if "T6" in tables:
        used.add("MX")
    if "T7" in tables or "T8" in tables:
        used.update(["CA","CB","I","V","DF","DE","DE2"])
    lines = [FIXED[n][0] for n in FIXED if n in used]
    lines += [TABLES[t] for t in tables]
    pool = names * 3 + sorted(used) * 2 + ["assert", "INT64_C"]

    def item(ps, depth):
        c = r.random()
        if ps and c < .35:
            return r.choice(ps)
        if c < (.5 if ps else .38):
            return "SHRT_MAX"
        if c < .52:
            return str(r.randint(1, 9))
        if tables and c < .57:
            t = r.choice(tables)
            x = r.choice([x for x in ROWF + ["Q1", "Q2"] if x in used] or names)
            return "%s(%s%s)" % (t, x, " DF(DE)()" if "DF" in used and r.random() < .5 else " Z" if "Z" in used and r.random() < .15 else "")
        if "CM" in used and depth <= 2 and r.random() < .08:
            lead = r.choice(["Z ", "Z ", "", "MX "]) if "Z" in used else ""
            return "%s(%s CM %s)" % (lead, item(ps, depth + 1), item(ps, depth + 1))
        n = r.choice(pool)
        if n in ("DE", "DE2"):
            return n + r.choice(["()", "()", ""])
        if n == "PK":
            return "PK()(%s, %s)" % (item(ps, depth + 1), item(ps, depth + 1))
        if n == "PK1":
            return "PK1(1)(%s, %s)" % (item(ps, depth + 1), item(ps, depth + 1))
        if kinds[n] == 0 or r.random() < .08:
            return n
        if depth > 3:
            return "7"
        args = [item(ps, depth + 1) if r.random() > .2 else item(ps, depth + 1) + " " + item(ps, depth + 1) for _ in range(kinds[n])]
        return n + "(" + ", ".join(args) + (")" if NOUNB or r.random() < .95 else "")

    for n in names:
        ps = ["x", "y"][:kinds[n]]
        if ps and r.random() < .3:
            body = r.choice(["1 ## " + r.choice(ps), r.choice(ps) + " ## 0", "3 ## " + ps[0]]) + " " + item(ps, 1)
        else:
            body = " ".join(item(ps, 0) for _ in range(r.choice([1, 1, 2, 3])))
        lines.append("#define " + n + ("(" + ", ".join(ps) + ")" if ps else "") + " " + body)
    r.shuffle(lines)
    tail = ["", "", "", "", " SHRT_MAX", " (SHRT_MAX, 0)", " 0)", " SHRT_MAX)", " (SHRT_MAX)", " , 0)"]
    if NOUNB:
        tail = ["", "", "", " SHRT_MAX", " (SHRT_MAX, 0)", " (SHRT_MAX)"]
    uses = [" ".join(item([], 0) for _ in range(r.choice([1, 1, 2, 3]))) + r.choice(tail) for _ in range(8)]
    return lines, uses


IV = "--iv" in sys.argv
PASTERS = ["G", "K", "G2", "P1", "P2", "P3", "P4", "P5", "D3", "VO", "VP", "Q1", "Q2"]


def gen_iv(r):
    """Dense in what (iv) decides: a listed name and pasting calls in one invocation tree, written beside, inside, or moved."""
    names = ["M%d" % i for i in range(r.randint(2, 4))]
    used = set(r.sample(PASTERS, r.randint(2, 5))) | set(r.sample(["I", "E1", "R1", "S1", "W", "Y", "V", "Z", "CM", "MX", "H"], r.randint(3, 6)))
    for n, needs in (("G2", ["G"]), ("VO", ["G2", "G"]), ("E1", ["I"]), ("Q1", ["P1"]), ("Q2", ["P2"])):
        if n in used:
            used.update(needs)
    pasters = sorted(used & set(PASTERS))
    wrappers = sorted(used & {"I", "E1", "R1", "S1", "W", "Y", "V"})
    kinds = {n: k for n, (_, k) in FIXED.items()}
    for n in names:
        kinds[n] = r.choice([0, 1, 2, 2])
    tables = []
    if r.random() < .5:
        tables = r.sample(sorted(TABLES), 1)
        if "T5" in tables:
            used.add("CM")
        if "T6" in tables:
            used.add("MX")

    def call(n, ps, depth):
        return n + "(" + ", ".join(seq(ps, depth + 1) for _ in range(kinds[n])) + ")"

    def item(ps, depth):
        c = r.random()
        if ps and c < .3:
            return r.choice(ps)
        if c < .55:
            return "SHRT_MAX" if "MX" not in used or r.random() < .85 else "MX"
        if c < .62 or depth > 2:
            return str(r.randint(1, 9))
        if c < .76:
            n = r.choice(pasters)
            return call(n, ps, depth) if r.random() > .06 else n
        if c < .84 and wrappers:
            n = r.choice(wrappers)
            if n in ("W", "Y"):
                f = r.choice(pasters + names) + (" Z" if "Z" in used and r.random() < .25 else "")
                inner = "(" + ", ".join(seq(ps, depth + 1) for _ in range(2)) + ")"
                if "CM" in used and r.random() < .3:
                    inner = "(" + seq(ps, depth + 1) + " CM " + seq(ps, depth + 1) + ")"
                return "%s(%s, %s)" % ((n, f, inner) if n == "W" else (n, inner, f))
            return call(n, ps, depth)
        if c < .88 and tables:
            x = r.choice(pasters + names) + (" Z" if "Z" in used and r.random() < .2 else "")
            return "%s(%s)" % (tables[0], x)
        if c < .9 and "CM" in used:
            return "%s(%s CM %s)" % (r.choice(["Z ", "Z ", ""]) if "Z" in used else "", seq(ps, depth + 1), seq(ps, depth + 1))
        n = r.choice(names)
        if kinds[n] == 0 or r.random() < .08:
            return n
        return call(n, ps, depth)

    def seq(ps, depth):
        return " ".join(item(ps, depth) for _ in range(r.choice([1, 1, 1, 2]) if depth < 3 else 1))

    lines = [FIXED[n][0] for n in FIXED if n in used]
    lines += [TABLES[t] for t in tables]
    for n in names:
        ps = ["x", "y"][:kinds[n]]
        if ps and r.random() < .2:
            body = r.choice(["1 ## " + r.choice(ps), r.choice(ps) + " ## 0", "3 ## " + ps[0]]) + " " + seq(ps, 1)
        else:
            body = " ".join(item(ps, 0) for _ in range(r.choice([1, 2, 2, 3])))
        lines.append("#define " + n + ("(" + ", ".join(ps) + ")" if ps else "") + " " + body)
    r.shuffle(lines)
    uses = [" ".join(item([], 0) for _ in range(r.choice([1, 2, 2, 3]))) + r.choice(["", "", "", " SHRT_MAX", " (SHRT_MAX, 0)"])
            for _ in range(8)]
    return lines, uses


# --opt: the name is one that -O defines.  A leak: gcc's tokens with `#define tolower(c) OPT(c)` differ from those without by more
# than each call `tolower (` becoming `OPT (` (the call is judged by another check): a paste or a string saw the name.
OPTMODE = "--opt" in sys.argv


def gen_opt(r):
    defs, uses = (gen_iv if IV else gen)(r)
    if r.random() < .6:
        defs = defs + ["#define S(x) #x", "#define XS(x) S(x)"]
        uses = [u if r.random() > .5 else r.choice(["XS(%s)", "S(%s)", "XS(I2(%s))"]) % u.replace(",", " ") for u in uses]
        defs = defs + ["#define I2(x) x"]

    def sub(text):
        return re.sub(r"SHRT_MAX", lambda m: r.choice(["tolower(1)", "tolower(1)", "tolower", "tolower(2 + 1)"]), text)

    return [sub(d) for d in defs], [sub(u) for u in uses]


def expand_opt(defs, use, optimized):
    prelude = ("#define tolower(c) OPT(c)\n" if optimized else "") + \
        "#define assert(e) ((e) ? 1 : 0)\n#define INT64_C(c) c ## L\n"
    p = subprocess.run(["gcc-16", "-std=c23", "-undef", "-nostdinc", "-E", "-P", "-x", "c", "-"],
                       input=prelude + "\n".join(defs) + "\n@@ " + use + "\n", capture_output=True, text=True)
    if p.returncode:
        return None
    return p.stdout.split("@@", 1)[1].split()


def tok_strings(s):
    return re.findall(r'"(?:\\.|[^"\\])*"|\w+|[^\w\s]', " ".join(s))


def expand(defs, use, v):
    # INT64_C as the front end's <stdint.h> has it: `c ## L`
    prelude = "#define SHRT_MAX %s\n#define assert(e) ((e) ? %s : 0)\n#define INT64_C(c) c ## L\n" % (v, v)
    p = subprocess.run(["gcc-16", "-std=c23", "-undef", "-nostdinc", "-E", "-P", "-x", "c", "-"],
                       input=prelude + "\n".join(defs) + "\n@@ " + use + "\n", capture_output=True, text=True)
    if p.returncode:
        return None
    return p.stdout.split("@@", 1)[1].split()


def tok(s):
    return re.findall(r"\w+|[^\w\s]", " ".join(s))


def one(k):
    r = random.Random(seed * 100000 + k)
    defs, uses = (gen_opt(r) if OPTMODE else (gen_iv if IV else gen)(r))
    out = []
    for j, u in enumerate(uses):
        a = expand_opt(defs, u, False) if OPTMODE else expand(defs, u, "111")
        b = expand_opt(defs, u, True) if OPTMODE else expand(defs, u, "222")
        if a is None or b is None:
            continue
        depth, bad = 0, False
        for ch in "".join(a):
            depth += (ch == "(") - (ch == ")")
            bad = bad or depth < 0
        if depth or bad:
            continue
        # `111L` is a suffix pasted onto the expanded number: the same value and type for both spellings
        if OPTMODE:
            without, built = tok_strings(a), tok_strings(b)
            # a `tolower (` that a macro put together after the name was passed by is no call for the preprocessor: it stays
            leak = len(without) != len(built) or any(
                x != y and not (x == "tolower" and y == "OPT" and without[k + 1:k + 2] == ["("])
                for k, (x, y) in enumerate(zip(without, built)))
        else:
            leak = [t.replace("111", "222") if t in ("111", "111L") else t for t in tok(a)] != tok(b)
        fn = "%s/%d_%d_%d.c" % (T, seed, k, j)
        with open(fn, "w") as f:
            f.write("#include <assert.h>\n#include <limits.h>\n#include <stdint.h>\n" + "\n".join(defs)
                    + "\n[[zz::yy(\n" + u + "\n)]] int q;\n")
        p = subprocess.run([BIN, "verify", fn], capture_output=True, text=True, env={**os.environ, "CERASTES_FUZZ": "1"})
        text = p.stdout + p.stderr
        front = re.search(r"error #\d+", text) is not None
        refused = "config_macro_read" in text
        other = not front and not refused and "nothing to verify" not in text
        newly = False
        if OLD and not refused and not front:
            q = subprocess.run([OLD, "verify", fn], capture_output=True, text=True)
            newly = "config_macro_read" in q.stdout + q.stderr
        out.append((fn, leak, front, refused, other, text if other else "", newly))
        if not (leak and not refused and not front):
            os.remove(fn)
    return out


os.makedirs(T, exist_ok=True)
with ThreadPoolExecutor(JOBS) as ex:
    res = [x for o in ex.map(one, range(N)) for x in o]
ok = [x for x in res if not x[2]]
missed = [x for x in ok if x[1] and not x[3]]
print("uses", len(res), "read by the front end", len(ok), "leaks", sum(x[1] for x in ok), "missed", len(missed),
      "refused without a leak", sum(x[3] and not x[1] for x in ok), "accepted", sum(not x[3] and not x[4] for x in ok),
      "other outcome", sum(x[4] for x in ok), "accepted by (iv) alone", sum(x[6] for x in ok))
for x in missed[:12]:
    print("MISS", x[0])
for x in [x for x in ok if x[4]][:3]:
    print("OTHER", x[0], x[5][:600])
