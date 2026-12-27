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


NUM = ["0","1","2","3","7","63","64","65","0x7fffffffffffffff","9223372036854775807","9223372036854775807L","9223372036854775808u","0u","1u","5UL","18446744073709551615u",
       "0xffffffffffffffff","0x8000000000000000","0x8000000000000000L","-1","'a'","'\\377'","'\\xff'","'ab'","L'a'","L'\\xffffffff'","'\\0'","0b101","1'0", "true","false","'\\n'","L'\\x80000000'"]
if C: NUM += ["5wb","5uwb"]
else: NUM += ["5z","5uz"]
OPS = ["+","-","*","/","%","<<",">>","<",">","<=",">=","==","!=","&","|","^","&&","||"]
if not C: OPS += ["and","or","xor","bitand","bitor","not_eq","<=>"]
class Case:
    def __init__(s, k): s.p=f"F{k}_"; s.h=[]; s.c=[]; s.n=0
    def obj(s, e):
        s.n+=1; m=f"{s.p}N{s.n}"; s.h.append(f"#define {m} {e}"); return m
    def e(s, d):
        r=rng.random()
        if d>3 or r<0.3:
            return rng.choice(NUM)
        if r<0.36: return s.obj("("+s.e(d+1)+")")
        if r<0.40:
            s.n+=1; m=f"{s.p}C{s.n}"; s.h.append(f"#define {m}(v) {rng.choice(['v ## L','(v ## UL)','v ## u','v ## LL'])}"); return f"{m}({rng.choice(['5','9223372036854775807','0x8000000000000000','0'])})"
        if r<0.48: return rng.choice(["-","~","!","+","- -"])+"("+s.e(d+1)+")"
        if r<0.58: return "("+s.e(d+1)+" ? "+s.e(d+1)+" : "+s.e(d+1)+")"
        return "("+s.e(d+1)+" "+rng.choice(OPS)+" "+s.e(d+1)+")"
    def build(s): return s.e(0)+rng.choice([" < "," > "," == ", " <= "])+s.e(0)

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
        holes = []
        left = div
        gate = 0
        while left:
            with open(hdr, "w") as f: pass
            span = write(left)
            t = open(prog).read()
            t = re.sub(r"extern int (R_\d+) ([01]);", r"int \1(void);", t)
            open(prog, "w").write(t)
            r = subprocess.run([W + "/build/ci/s1/memrun", os.environ.get("BIN", W + "/build/cerastes"), "verify", prog, "--std=" + mode,
                                "--cerastes_verify_selftest=system_fixture", "--cerastes_verify_selftest=silicon_timeout", f"--keep-vpr={D}/fuzz/k.vpr"],
                               capture_output=True, text=True, errors="replace")
            out = re.sub(r"\n\s+", " ", r.stdout + r.stderr)
            lines = {int(m) for m in re.findall(re.escape(os.path.basename(prog)) + r"\"?(?:, line |:)(\d+): (?:catastrophic )?error", out)}
            keep = [(k, c, cond) for k, c, cond in left if not any(l in lines for l in range(span[k][0], span[k][1] + 1))]
            if "ambiguous_source_text" in out: gate += len(left) - len(keep)
            if r.returncode == 3 or len(keep) == len(left):
                holes = keep
                if r.returncode != 3: print("NOTE rc", r.returncode, prog, out[:1500])
                break
            left = keep
        print(f"{tag}: valid {valid} diverge {len(div)} gate {gate} holes {len(holes)}", flush=True)
        for k, c, cond in holes:
            print("HOLE", k, "| H:", " ; ".join(c.h), "| P:", " ; ".join(c.c), "| #if", cond, flush=True)
        if not holes: os.unlink(prog)
        else: subprocess.run(["cp", hdr, f"{D}/fuzz/h{tag}.h"])
    finally:
        os.unlink(hdr)
for b in range(batches): run_batch(b)
