#!/usr/bin/env python3
# Differential fuzz: EDG's branch of an #if against gcc-16/clang-21 (C23) or g++-16/clang++-21 (C++20); every divergence is given to
# cerastes, which must refuse a line of the case.  usage: fuzz.py <seed> <batches> <mode c23|c++20>
import random, re, subprocess, sys, os
W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci"
D = W + "/build/ci/s1/audit-f2"
FIX = W + "/scripts/testdata/system_fixture/include"
seed, batches, mode = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
C = mode == "c23"
ext = "c" if C else "cpp"
rng = random.Random(seed)
BIG = ["9223372036854775808", "18446744073709551615", "0x8000000000000000", "0xffffffffffffffff", "9223372036854775807",
       "01000000000000000000000", "18446744073709551616", "922337203685477580", "1844674407370955161"]
SMALL = ["0", "1", "5", "8", "80", "0x1F", "2u", "3L", "7ULL", "9223372036854775808u"]
SUF = ["L", "UL", "U", "LL", "ULL", "u", "llu", "8", "0", "wb", "uwb", "z", "uz", "_HID", "lL"]

class Case:
    def __init__(s, k):
        s.p = f"F{k}_"
        s.h, s.c = [], []
        s.obj, s.fn1, s.maker, s.left, s.opens, s.alias = [], [], [], [], [], []
        s.n = 0
    def name(s, t):
        s.n += 1
        return f"{s.p}{t}{s.n}"
    def d(s, text):
        (s.c if rng.random() < 0.07 else s.h).append("#define " + text)
    def number(s):
        return rng.choice(BIG if rng.random() < 0.6 else SMALL)
    def arg(s, depth):
        r = rng.random()
        if r < 0.55: return s.number()
        if r < 0.75 and s.obj: return rng.choice(s.obj)
        return s.expr(depth + 1)
    def atom(s, depth):
        r = rng.random()
        if depth > 3 or r < 0.15: return s.number()
        if r < 0.42 and s.maker: return f"{rng.choice(s.maker)}({s.arg(depth)})"
        if r < 0.55 and s.fn1: return f"{rng.choice(s.fn1)}({s.expr(depth+1)})"
        if r < 0.67 and s.left:
            l, suffixes = rng.choice(s.left)
            t = rng.choice(suffixes)
            return f"{l}({t})" if rng.random() < 0.75 else f"{l}({t}({s.arg(depth)}))"
        if r < 0.76 and s.obj: return rng.choice(s.obj)
        if r < 0.82 and s.opens:
            o, z = rng.choice(s.opens)
            return f"{o} {s.expr(depth+1)} {z}"
        if r < 0.86 and s.alias: return f"{rng.choice(s.alias)}({s.arg(depth)})"
        if r < 0.90: return f"{s.number()} ## {rng.choice(SUF)}"
        if r < 0.95: return "(" + s.expr(depth + 1) + ")"
        return "-" + s.atom(depth + 1)
    def expr(s, depth):
        a = s.atom(depth)
        r = rng.random()
        if r < 0.75: return a
        return a + rng.choice([" + ", " | ", " < ", " > ", " - ", " && ", " == "]) + s.atom(depth)
    def body(s):
        e = s.expr(0)
        r = rng.random()
        if r < 0.65: return "(" + e + ")"
        if r < 0.75: return "(-1 < " + e + ")"
        return e
    def build(s):
        for _ in range(rng.randint(1, 3)):
            m = s.name("C")
            v = rng.choice(["v", "v", "v", "L", "UL"])
            suf = rng.choice(SUF)
            shape = rng.random()
            if shape < 0.6: b = f"{v} ## {suf}"
            elif shape < 0.75: b = f"({v} ## {suf})"
            elif shape < 0.85: b = v
            elif shape < 0.9: b = f"{v} %:%: {suf}"
            elif shape < 0.95: b = f"{v} ## {suf} {rng.choice(s.fn1) if s.fn1 else ''}"
            else: b = f"({v})"
            s.d(f"{m}({v}) {b}"); s.maker.append(m)
            if rng.random() < 0.1:
                s.h += [f"#undef {m}", f"#define {m}({v}) {v} ## {rng.choice(SUF)}"]
        for _ in range(rng.randint(1, 2)):
            m = s.name("I")
            b = rng.choice([f"{m}(x) x", f"{m}(x) (x)", f"{m}(...) __VA_ARGS__", f"{m}(...) __VA_OPT__(__VA_ARGS__)", f"{m}(x, ...) x __VA_OPT__(+1)",
                            f"{m}(x) x x ## __VA_X", f"{m}(...) __VA_OPT__(9223372036854775808)"] if rng.random() < .4 else [f"{m}(x) x"])
            s.d(b); s.fn1.append(m)
        if rng.random() < 0.5:
            a = s.name("A"); s.d(f"{a} {rng.choice(s.maker + s.fn1)}"); s.alias.append(a)
        if rng.random() < 0.6:
            l = s.name("L"); q = s.name("Q")
            s.d(f"{l}(a) {q} ## a" if rng.random() < .8 else f"{l}(a) {q} %:%: a")
            sx = ["_N"]
            s.d(f"{q}_N {s.number()}")
            for m in rng.sample(s.maker, 1):
                s.d(f"{q}{m}(x) x"); sx.append(m)
            if rng.random() < 0.5:
                s.d(f"{q}_O {rng.choice(s.fn1 + [l])}("); s.d(f"{q}_Z )")
                s.opens.append((f"{l}(_O)", f"{l}(_Z)"))
            s.left.append((l, sx))
        if rng.random() < 0.3:
            o, z = s.name("O"), s.name("Z")
            s.d(f"{o} {rng.choice(s.fn1 + [x for x, _ in s.left])}("); s.d(f"{z} )"); s.opens.append((o, z))
        for _ in range(rng.randint(1, 4)):
            o = s.name("N"); s.d(f"{o} {s.body()}"); s.obj.append(o)
            if rng.random() < 0.08: s.h += [f"#undef {o}", f"#define {o} {s.body()}"]
        r = rng.random()
        line = rng.choice(s.obj) if r < 0.7 else s.expr(1).replace("##", "+")
        cond = rng.choice(["-1 < {}", "{} > -1", "-1 < ({})", "{}", "!({})", "({}) - 1 > 0", "0 > {}"]).format(line)
        return cond

INC = ["-isystem", FIX]
def values(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    v = dict(re.findall(r"\bR_(\d+) ([01])\b", r.stdout))
    return v, r.stderr

def errors_native(err, prog):
    return {int(m) for m in re.findall(re.escape(prog) + r":(\d+):\d+: (?:fatal )?error", err)}

def run_batch(b):
    tag = f"{seed}_{b}_{'c' if C else 'x'}"
    hdr = f"{FIX}/sysfix_auditf_9{seed%10}.h"
    prog = f"{D}/fuzz/p{tag}.{ext}"
    def write(cases):
        with open(hdr, "w") as f:
            for _, c, _ in cases: f.write("\n".join(c.h) + "\n")
        lines = [f"#include <{os.path.basename(hdr)}>"]
        span = {}
        for k, c, cond in cases:
            a = len(lines) + 1
            lines += c.c
            lines += [f"#if {cond}", f"int R_{k} 1;" if False else f"extern int R_{k} 1;", "#else", f"extern int R_{k} 0;", "#endif"]
            span[k] = (a, len(lines))
        with open(prog, "w") as f: f.write("\n".join(lines) + "\n")
        return span
    cases = []
    for k in range(400):
        c = Case(k); cond = c.build(); cases.append((k, c, cond))
    span = write(cases)
    try:
        fe = [W + "/scripts/cerastes-fe.sh", "--c23" if C else "--c++20", "-E", "--error_limit", "1000000", "--sys_include", FIX, prog]
        ev, eerr = values(fe)
        flat = re.sub(r"\n +", "", eerr)
        eb = {int(m) for m in re.findall(r"line (\d+): (?:catastrophic )?error", re.sub(r"\n\s+", " ", eerr))}
        nat = []
        for cc in (["gcc-16", "clang-21"] if C else ["g++-16", "clang++-21"]):
            extra = ["-ferror-limit=0"] if "clang" in cc else ["-fmax-errors=0"]
            v, err = values([cc, "-std=" + mode, "-E", *extra, *INC, prog])
            nat.append((v, errors_native(err, prog)))
        div = []
        valid = 0
        for k, c, cond in cases:
            a, z = span[k]
            rngl = range(a, z + 1)
            if any(l in eb for l in rngl) or str(k) not in ev: continue
            ok = [v[str(k)] for v, e in nat if str(k) in v and not any(l in e for l in rngl)]
            valid += bool(ok)
            if any(x != ev[str(k)] for x in ok): div.append((k, c, cond))
        n = {"refused": 0, "stated": 0, "written": 0}
        idr = re.compile(r"[A-Za-z_$][\w$]*")
        suf = re.compile(r"^\(?\s*(\w+)\s*(?:##|%:%:)\s*(?:[uU](?:l|L|ll|LL)?|(?:l|L|ll|LL)[uU]?)\s*\)?$")
        for k, c, cond in div:
            with open(hdr, "w") as f: f.write("\n".join(c.h) + f"\n#if {cond}\n#define SYS 1\n#else\n#define SYS 0\n#endif\n")
            with open(prog, "w") as f: f.write("\n".join(c.c) + f"\n#include <{os.path.basename(hdr)}>\nint f(void)\n{{\n  return SYS;\n}}\n")
            # the order of the definitions changes nothing for the condition, but the branch is checked again
            r = subprocess.run([W + "/build/ci/s1/memrun", W + "/build/cerastes", "verify", prog, "--std=" + mode,
                                "--cerastes_verify_selftest=system_fixture", "--cerastes_verify_selftest=silicon_timeout", f"--keep-vpr={D}/fuzz/ks.vpr"],
                               capture_output=True, text=True, errors="replace")
            if r.returncode == 2: n["refused"] += 1; continue
            defs = {}
            for d in c.h + c.c:
                m = re.match(r"#define (\w+)(\([^)]*\))?\s*(.*)", d)
                if m: defs.setdefault(m.group(1), []).append(m.group(3))
            seen, st = set(), idr.findall(cond)
            while st:
                x = st.pop()
                if x in seen or x not in defs: continue
                seen.add(x)
                for bd in defs[x]: st += idr.findall(bd)
            lists = [bd for x in seen for bd in defs[x]]
            unchecked = [bd for bd in lists if ("##" in bd or "%:%:" in bd) and not suf.match(bd)]
            written = [m for bd in lists for m in re.findall(r"\b(?:9223372036854775808|18446744073709551615)\b", bd)]
            if not unchecked: print("HOLE", k, "| H:", " ; ".join(c.h), "| P:", " ; ".join(c.c), "| #if", cond, flush=True)
            elif written: n["written"] += 1; print("WRITTEN", k, "| H:", " ; ".join(c.h), "| P:", " ; ".join(c.c), "| #if", cond, flush=True)
            else: n["stated"] += 1
        print(f"{tag}: valid {valid} diverge {len(div)} {n}", flush=True)
        os.unlink(prog)
    finally:
        os.unlink(hdr)
for b in range(batches): run_batch(b)
