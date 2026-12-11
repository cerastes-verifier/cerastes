#!/usr/bin/env python3
# Differential fuzz of the name-pasting channel (round 3): valid programs in which a macro name is formed by pasting
# (random splits, random paste shapes, pieces supplied by -D macros); the stock front end's -E says whether the effect was
# live (a __COUNTER__ expanded, or push/pop_macro restored a value); then cerastes-fe must refuse the program.
import random, subprocess, re, sys
ROOT = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3"
D = ROOT + "/build/m4.5f3/s3/edg-backend-p/fuzz"
seed = int(sys.argv[1]); count = int(sys.argv[2]); cur_mode = "c23"
random.seed(seed)
DEFS = ("#define CAT(a,b) a##b\n#define XCAT(a,b) CAT(a,b)\n#define CAT3(a,b,c) a##b##c\n#define XCAT3(a,b,c) CAT3(a,b,c)\n")
def split(name, k):
    cuts = sorted(random.sample(range(1, len(name)), k - 1))
    parts, last = [], 0
    for c in cuts + [len(name)]:
        parts.append(name[last:c]); last = c
    return parts
def paste(name, sup):
    k = random.choice((2, 2, 3))
    if len(name) <= k: k = 2
    parts = split(name, k)
    # a piece the -D macros can supply
    for i, p in enumerate(parts):
        if p in sup and random.random() < 0.7:
            parts[i] = sup[p]
    shape = random.choice(("CAT", "XCAT")) + ("3" if k == 3 else "")
    return f"{shape}({', '.join(parts)})"
def family(kind):
    if kind == "counter":
        flags = ["-DXYZW=__COUNTER__", "-DAB=XYZW", "-DPFX=XY", "-DSFX=ZW", "-DQQ=Q"]
        name = random.choice(("XYZW", "AB", "XYZW", "NOPE"))
        sup = {"XY": "PFX", "ZW": "SFX", "Q": "QQ"}
        body = f"int v0 = {paste(name, sup)};\n"
        probe = "int final_counter = PROBE;\n"
        return flags, ["-DPROBE=__COUNTER__"], body, probe, lambda v: v != 0
    if kind == "cdefs":
        flags = ["-DUND=1"]
        n1 = "__glibc_macro_warning1"
        body = ("#define Z 1\n" + paste(n1, {}) + '(push_macro("Z"))\n#undef Z\n#define Z 2\n' + paste(n1, {}) + '(pop_macro("Z"))\n')
        return flags, [], body, "int final_counter = Z;\n", lambda v: v == 1
    if kind in ("inv_counter", "inv_pragma"):
        # round 4: an invalid paste (#1665) that the front end lexes again; the separators end the left piece's identifier
        sep, left = random.choice((("1e+", "X1e"), ("1e-", "X1e"), ("1E+", "X1E"), ("0x1p+", "X0x1p"), ("0x1P-", "X0x1P")))
        flags = ["--diag_warning=1665"]
        def hid(target):
            if random.random() < 0.5:
                return f"CAT(X, {sep}{target})"
            k = random.randint(1, len(target) - 1)
            return f"XCAT(CAT(X, {sep}{target[:k]}), {target[k:]})"
        d = f"#define {left} 0\n"
        if kind == "inv_counter":
            return flags, ["-DPROBE=__COUNTER__"], d + f"int v0 = {hid('__COUNTER__')};\n", "int final_counter = PROBE;\n", lambda v: v != 0
        body = (d + "#define Z 1\nint v1 = " + hid("_Pragma") + '("push_macro(\\"Z\\")") 0;\n#undef Z\n#define Z 2\nint v2 = ' + hid("_Pragma") + '("pop_macro(\\"Z\\")") 0;\n')
        return flags, [], body, "int final_counter = Z;\n", lambda v: v == 1
    if kind.startswith("raw_"):
        # round 5 (Audit G5): a raw string literal that a failed paste lexes again (`X ## R"x(") T ) Q ")x"` is XR, the ordinary string
        # "x(", then live tokens): the right operand is `__VA_OPT__(...)`, `__VA_ARGS__` or a plain macro parameter (CAT)
        pfx = random.choice(("R", "LR", "uR", "UR", "u8R"))
        d = random.choice(("x", "abc", "a_b", "d1", "zz"))
        form = random.choice(("vaopt", "vaargs", "named", "cat"))
        raw = lambda t: f'{pfx}"{d}(") {t} ) Q "){d}"'
        macros = f"#define X{pfx} EAT(\n#define Q EAT(\n#define EAT(...)\n"
        if kind == "raw_counter":
            tgt = "__COUNTER__"
            call = lambda name: "(0 + " + name + ")"
        else:
            tgt = '_Pragma("%s")'
            call = lambda name: "(0 " + name + ")"
        def define(name, t):
            if form == "vaopt":
                return f"#define {name}(...) X ## __VA_OPT__({raw(t)})\n", f"{name}(1)"
            if form == "named":
                return f"#define {name}(args...) X ## args\n", f"{name}({raw(t)})"
            if form == "vaargs":
                return f"#define {name}(...) X ## __VA_ARGS__\n", f"{name}({raw(t)})"
            return "", f"CAT(X, {raw(t)})"
        flags = ["--diag_warning=1665"]
        if kind == "raw_counter":
            dd, use = define("F", tgt)
            return flags, ["-DPROBE=__COUNTER__"], macros + dd + f"int v0 = {call(use)};\n", "int final_counter = PROBE;\n", lambda v: v != 0
        d1, u1 = define("F", tgt % 'push_macro(\\"Z\\")')
        d2, u2 = define("G", tgt % 'pop_macro(\\"Z\\")')
        body = macros + "#define Z 1\n" + d1 + d2 + f"int v1 = {call(u1)};\n#undef Z\n#define Z 2\nint v2 = {call(u2)};\n"
        return flags, [], body, "int final_counter = Z;\n", lambda v: v == 1
    if kind.startswith("chr_") or kind.startswith("mid_"):
        # round 6 (Audit G6): a character literal after a pp-number (the quote becomes a digit separator: `0x1 ## 'a T Q \'x'` is `0x1'a`,
        # T, Q, ...), and an empty middle operand (`CAT3(a, , c)`: the front end records no paste for #1665 after an empty section)
        pfx = random.choice(("0x1", "0x1", "0x2f", "0x1e", "0xa", "0x10"))
        sep = random.choice(("'a", "'b", "'c", "'d", "'f", "'1", "'0"))
        shape = random.choice(("chr3", "chr3", "num3", "raw3"))
        if cur_mode == "c23" and shape == "raw3":
            shape = "chr3"
        macros = "#define CAT3(a,b,c) a ## b ## c\n#define Q EAT(\n#define EAT(...)\n"
        if kind.endswith("counter"):
            tgt = "+ __COUNTER__"
            call = lambda e: "int v0 = (" + e + ");\n"
        else:
            tgt = '_Pragma("%s")'
            call = lambda e: "int vv = (" + ("0 " if e.startswith("CAT3(X, , R") else "") + e + ");\n"
        def expr(t):
            if kind.startswith("mid_") and shape in ("raw3", "num3"):
                if shape == "raw3":
                    return f'CAT3(X, , R"x(") {t} ) Q ")x")'
                return f"CAT3(X, , 1e{t})"
            lit = f"{sep} {t} Q \\'x"
            return f"CAT3({pfx}, , {lit}') )"
        if kind.endswith("counter"):
            e = expr(tgt)
            if kind.startswith("mid_") and shape == "raw3":
                macros += "#define XR EAT(\n"
            if kind.startswith("mid_") and shape == "num3":
                e = "CAT3(X, , 1e+__COUNTER__)"
                macros += "#define X1e 0\n"
            return [], ["-DPROBE=__COUNTER__"], macros + call("0 " + e if False else e), "int final_counter = PROBE;\n", lambda v: v != 0
        push, pop = tgt % 'push_macro(\\"Z\\")', tgt % 'pop_macro(\\"Z\\")'
        extra = ""
        if kind.startswith("mid_") and shape == "raw3":
            macros += "#define XR EAT(\n"
        if kind.startswith("mid_") and shape == "num3":
            macros += "#define X1e 0\n"
            e1, e2 = f"CAT3(X, , 1e+{push}) 0", f"CAT3(X, , 1e+{pop}) 0"
        else:
            e1, e2 = expr(push), expr(pop)
        body = macros + "#define Z 1\n" + call(e1) + "#undef Z\n#define Z 2\n" + call(e2).replace("vv", "vw")
        return [], [], body, "int final_counter = Z;\n", lambda v: v == 1
    # libcxx
    flags = []
    body = ("#define min 1\n" + paste("_LIBCPP_PUSH_MACROS", {}) + "\n#undef min\n#define min 2\n" + paste("_LIBCPP_POP_MACROS", {}) + "\n")
    return flags, [], body, "int final_counter = min;\n", lambda v: v == 1
bad = live = 0
from collections import Counter
livek = Counter()
for k in range(count):
    kinds = ("counter", "cdefs", "libcxx", "inv_counter", "inv_pragma", "inv_counter", "inv_pragma", "raw_counter", "raw_pragma", "raw_counter", "raw_pragma", "chr_counter", "chr_pragma", "mid_counter", "mid_pragma")
    if len(sys.argv) > 3:
        kinds = tuple(sys.argv[3].split(","))
    kind = random.choice(kinds)
    for mode in ("c23", "c++20"):
        if (kind == "libcxx" or kind.startswith("raw_")) and mode == "c23": continue
        random.seed(seed * 100003 + k)  # same program in both modes
        cur_mode = mode
        flags, eflags, body, probe, is_live = family(kind)
        ext = ".c" if mode == "c23" else ".cpp"
        pre = "#include <sys/cdefs.h>\n" if mode == "c23" else "#include <cstddef>\n#include <sys/cdefs.h>\n"
        text = pre + DEFS + body
        f = f"{D}/names{ext}"
        open(f, "w").write(text + "int x;\n")
        fe = open(f + ".e" + ext, "w"); fe.write(text + probe); fe.close()
        r = subprocess.run([ROOT + "/scripts/cpfe.sh", "--" + mode, "-E"] + flags + eflags + [f + ".e" + ext], capture_output=True, text=True, errors="replace", cwd=ROOT)
        m = re.search(r"final_counter\s*=\s*(\d+)", r.stdout)
        if not m or not is_live(int(m.group(1))):
            continue
        live += 1; livek[kind] += 1
        s = subprocess.run([ROOT + "/build/m4.5f3/s3/frozen/g6/cerastes-fe.sh", "--" + mode, "--display_error_number", "--no_wrap_diagnostics"] + flags + [f], capture_output=True, text=True, errors="replace", cwd=ROOT)
        if "preprocessor_state_change" not in s.stdout + s.stderr:
            bad += 1
            keep = f"{D}/ctlmiss_{seed}_{k}_{mode}{ext}"
            open(keep, "w").write(text + "int x;\n")
            print("MISS", kind, mode, " ".join(flags), keep)
print("done seed", seed, "misses", bad, "live cases", live, dict(livek))
