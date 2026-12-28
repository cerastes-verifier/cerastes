#!/usr/bin/env python3
# Lengths of stringized texts over variadic macros and <cerastes.h>'s macros: the front end, gcc 16, clang 21, and whether a build accepts each as an
# array bound.  Usage: . S/dev/build/env.sh; compare4.py <cerastes> <cerastes-fe> <outdir> [jobs]
import concurrent.futures, itertools, os, random, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
W = HERE.split("/build/m5b-keep-written/")[0]
BINARY, FE, OUT = sys.argv[1:4]
JOBS = int(sys.argv[4]) if len(sys.argv) > 4 else 8
random.seed(2025)

DEFS = {
    "S_": "#define S_(x) #x",
    "XS": "#define XS(x) S_(x)",
    "XXS": "#define XXS(x) XS(x)",
    "STR": "#define STR(...) #__VA_ARGS__",
    "XSTR": "#define XSTR(...) STR(__VA_ARGS__)",
    "XXSTR": "#define XXSTR(...) XSTR(__VA_ARGS__)",
    "SVB": '#define SVB(...) "<" #__VA_ARGS__ ">"',
    "XVB": "#define XVB(...) SVB(__VA_ARGS__)",
    "TWICE": '#define TWICE(...) #__VA_ARGS__ "x" #__VA_ARGS__',
    "XTWICE": "#define XTWICE(...) TWICE(__VA_ARGS__)",
    "SVF": "#define SVF(a, ...) #__VA_ARGS__",
    "XVF": "#define XVF(...) SVF(__VA_ARGS__)",
    "XVF1": "#define XVF1(a, ...) STR(__VA_ARGS__)",
    "TV": "#define TV(a, b) #b",
    "XTV": "#define XTV(...) TV(__VA_ARGS__)",
    "XVP": "#define XVP(...) S_(__VA_ARGS__)",
    "XPV": "#define XPV(x) STR(x)",
    "HEAD": "#define HEAD(a, ...) #a",
    "XHEAD": "#define XHEAD(...) HEAD(__VA_ARGS__)",
    "BOTH": "#define BOTH(x, ...) #x #__VA_ARGS__",
    "XBOTH": "#define XBOTH(x, ...) BOTH(x, __VA_ARGS__)",
    "KEEPT": "#define KEEPT(x, ...) x S_(x)",
    "EMPTY": "#define EMPTY",
    "NSTR": "#define NSTR(args...) #args",
    "XNSTR": "#define XNSTR(args...) STR(args)",
    "VOPT": "#define VOPT(...) __VA_OPT__() STR(__VA_ARGS__)",
    "ROPT": "#define ROPT(...) #__VA_ARGS__ __VA_OPT__()",
}

# <cerastes.h>'s function-like macros with their parameter counts (include/cerastes.h; "..." counts as one), and its object-like ones
FUNCTION_LIKE = {
    "cerastes_old": 1, "cerastes_old_value": 1, "cerastes_whole": 1, "cerastes_unfolding": 2, "cerastes_seq": 1, "cerastes_seq_empty": 1,
    "cerastes_seq_of": 2, "cerastes_seq_len": 1, "cerastes_seq_at": 2, "cerastes_seq_concat": 2, "cerastes_seq_take": 2, "cerastes_seq_drop": 2,
    "CERASTES_REQUIRES": 1, "CERASTES_PRE": 1, "CERASTES_ENSURES": 1, "CERASTES_POST": 1, "CERASTES_INVARIANT": 1, "CERASTES_KEEPS": 1,
    "CERASTES_DECREASES": 1, "CERASTES_CHECK": 1, "CERASTES_FOLD": 1, "CERASTES_UNFOLD": 1, "CERASTES_OWNING_N": 1, "CERASTES_GHOST": 1,
    "CERASTES_LEMMA": 1,
}
OBJECT_LIKE = ["CERASTES_PREDICATE", "CERASTES_PURE", "CERASTES_OWNING", "CERASTES_UNINIT", "CERASTES_REF_TO_UNINIT", "CERASTES_MUST_INIT",
               "CERASTES_NOT_INVALIDATING", "CERASTES_LEMMA_ANCHOR_", "CERASTES_H", "CERASTES_ATTRIBUTES_"]


def check_header():
    text = open(os.path.join(W, "include/cerastes.h")).read()
    names = set(re.findall(r"^#\s*define\s+(\w+)", text, re.M))
    listed = set(FUNCTION_LIKE) | set(OBJECT_LIKE)
    assert names == listed, (names - listed, listed - names)


HEADS = ["XS", "XSTR", "S_", "STR", "XXSTR", "XXS", "XVB", "XVF"]


def cerastes_tokens(name):
    n = FUNCTION_LIKE[name]
    args = {"cerastes_old": [["a"]], "cerastes_old_value": [["a"]], "cerastes_whole": [["a"]], "cerastes_unfolding": [["P"], ["e"]],
            "cerastes_seq": [["int"]], "cerastes_seq_empty": [["int"]], "cerastes_seq_of": [["int"], ["1"], ["2"]],
            "cerastes_seq_len": [["s"]], "cerastes_seq_at": [["s"], ["i"]], "cerastes_seq_concat": [["s"], ["t"]],
            "cerastes_seq_take": [["s"], ["2"]], "cerastes_seq_drop": [["s"], ["1"]]}.get(name, [["a"]] * n)
    out = [name, "("]
    for i, a in enumerate(args):
        if i:
            out.append(",")
        out += a
    out.append(")")
    return out


def spellings(tokens, limit=128):
    """The invocation with each joint (between two of its tokens) empty or one space, all if few, else a sample; then one other white space at
    one joint at a time."""
    joints = len(tokens) - 1
    fill = ["", " "]
    combos = list(itertools.product(fill, repeat=joints))
    if len(combos) > limit:
        combos = [tuple([""] * joints), tuple([" "] * joints)] + random.sample(combos, limit - 2)

    def join(c):
        return tokens[0] + "".join(j + t for j, t in zip(c, tokens[1:]))

    out = [join(c) for c in combos]
    for k in range(joints):
        for odd in ("  ", "\t", "/**/", " /*c*/ ", "\\\n", "\n"):
            c = [""] * joints
            c[k] = odd
            out.append(join(c))
            c = [" "] * joints
            c[k] = odd
            out.append(join(c))
    return out


AROUND = [("", ""), ("x ", " y"), ("-", "-"), ("- ", " -"), ("(", ")"), ("+", ";"), ("x", ""), ("", "x"), ("\"q\"", "\"r\""), ("1 ", " .")]


def cerastes_texts():
    out = []
    for name in FUNCTION_LIKE:
        tokens = cerastes_tokens(name)
        forms = spellings(tokens)
        for head in ("XS", "XSTR"):
            for f in forms:
                out.append("%s(%s)" % (head, f))
        plain = [tokens[0] + "".join(tokens[1:]), " ".join(tokens), "%s(%s)" % (name, "".join(tokens[2:-1]))]
        for head in HEADS:
            for p in plain:
                for b, a in AROUND:
                    if not (b and (b[-1].isalnum())):
                        out.append("%s(%s%s%s)" % (head, b, p, a))
        for head in ("XS", "XSTR", "S_", "STR"):
            out.append("%s(%s %s)" % (head, plain[0], plain[0]))
            out.append("%s(%s%s)" % (head, plain[0], plain[0]))
            out.append("%s( %s )" % (head, plain[0]))
            out.append("%s(%s)" % (head, name))
            out.append("%s(%s x)" % (head, name))
    for name in OBJECT_LIKE:
        for head in HEADS:
            for f in ("{n}", " {n} ", "a {n} b", "a {n}", "{n} b", "-{n}-", "a({n})b"):
                out.append("%s(%s)" % (head, f.format(n=name)))
    empties = [
        "cerastes_old()", "cerastes_old( )", "cerastes_unfolding(,)", "cerastes_unfolding(P,)", "cerastes_unfolding(,e)", "cerastes_unfolding( , )",
        "cerastes_seq()", "cerastes_seq_empty()", "cerastes_seq_empty( )", "cerastes_seq_of(int)", "cerastes_seq_of(int,)", "cerastes_seq_of(int, )",
        "cerastes_seq_of(,)", "cerastes_seq_of(, 1)", "cerastes_seq_of(int,,)", "cerastes_seq_of(int, 1,)", "cerastes_seq_len()", "cerastes_seq_len( )",
        "cerastes_seq_at(s,)", "cerastes_seq_at(,i)", "cerastes_seq_at(,)", "cerastes_seq_concat(,)", "cerastes_seq_concat(a,)", "cerastes_seq_concat(,b)",
        "cerastes_seq_take(,)", "cerastes_seq_drop(s,)", "cerastes_old_value()", "cerastes_whole()", "cerastes_old(EMPTY)", "cerastes_seq_of(int, EMPTY)",
        "cerastes_seq_len(EMPTY)", "cerastes_old(a EMPTY)", "EMPTY cerastes_old(a)", "cerastes_old(a) EMPTY", "cerastes_old(a) EMPTY b",
    ]
    nested = [
        "cerastes_old(cerastes_seq_len(s))", "cerastes_seq_len(cerastes_seq_empty(int))", "cerastes_seq_len( cerastes_seq_empty( int ) )",
        "cerastes_seq_concat(cerastes_seq_of(int,1), cerastes_seq_take(s, 2))", "cerastes_seq_at(cerastes_seq_empty(int), 0)",
        "cerastes_seq_drop(cerastes_seq_take(s,2),0) == cerastes_seq_empty(int)", "cerastes_old(cerastes_old(a))",
        "cerastes_seq_len(s) + cerastes_seq_len(t)", "cerastes_seq_len(s)+cerastes_seq_len(t)", "f(cerastes_old(a),cerastes_old(b))",
        "cerastes_old(a) , cerastes_old(b)", "cerastes_old(a),cerastes_old(b)", "cerastes_old(a) ,cerastes_old(b)",
        "cerastes_old(a[0]) == cerastes_old(b . c->d)", "cerastes_old(a  +  b)", "cerastes_seq_of(int, a , b,c )", "cerastes_seq_of(unsigned  long, 1)",
    ]
    token = re.compile(r"[A-Za-z_]\w*|\d+|->|==|\+\+|[^\sA-Za-z_0-9]")
    for t in empties + nested:
        for f in spellings(token.findall(t), limit=48):
            out.append("XS(%s)" % f)
            out.append("XSTR(%s)" % f)
    for t in empties + nested:
        for head in HEADS:
            out.append("%s(%s)" % (head, t))
            out.append("%s( x %s y )" % (head, t))
    return out


ATOMS = ["a", "b c", "", "f(x, y)", "{1", "2}", '"s  t"', "'q'", "+", "-1", "x.y", "<:", "==", "EMPTY"]
SEPS = [",", " ,", ", ", " , ", "  ,  ", ",\t", "\t,", ",/**/", "/**/,", " /*c*/ , ", ",\\\n", "\\\n,", ",\n", "\n,", ",\n\n  "]
ENDS = ["", " ", "  ", "\t", "/**/", " /*c*/ ", "\\\n", "\n"]
VARIADIC_HEADS = ["STR", "XSTR", "XXSTR", "SVB", "XVB", "TWICE", "XTWICE", "SVF", "XVF", "XVF1", "XTV", "XVP", "XPV", "XHEAD", "BOTH", "XBOTH",
                  "S_", "XS", "KEEPT"]
FIXED = [
    "", " ", "\t", "/**/", "\\\n", "\n", ",", " , ", ",,", " , , ", ",,,", "a,", "a ,", "a, ", ",a", " , a", "a,,b", "a, ,b", "a b", "a  b", "a\tb", "a/**/b",
    "a \\\nb", "a\\\nb", "a //c\n b", "a, b", "a ,b", "a , b , c", "  a  ,  b  ", "a\n,\nb", "(a , b)", "(a,b), c", "[1 ,2]", "{ 1 , 2 }", '"a,b" , c',
    "'\\'' , \"\\\"\"", "x = 1 , y", "a ## b , # c", "a EMPTY , b", "EMPTY, a", "a, EMPTY", "EMPTY, EMPTY", "a , EMPTY EMPTY , b", "abc", " abc ",
    "1.5e+10 , 0x1p-2", "\\u00e9 , é", "a->*b, ::c", "a...b , ...", "... ", "a, ...",
]


def variadic_texts():
    lists = list(FIXED)
    for a, s, b in itertools.product(["a", "", "f(x, y)", '"s  t"'], SEPS, ["b", "", "c  d"]):
        lists.append(a + s + b)
    for _ in range(400):
        n = random.randint(1, 4)
        t = random.choice(ENDS) + random.choice(ATOMS)
        for _ in range(n - 1):
            t += random.choice(SEPS) + random.choice(ATOMS)
        t += random.choice(ENDS)
        lists.append(t)
    out = []
    for i, t in enumerate(lists):
        heads = VARIADIC_HEADS + ["NSTR", "XNSTR", "VOPT", "ROPT"] if i < len(FIXED) else random.sample(VARIADIC_HEADS[:-3], 5) + ["XSTR"]
        for h in heads:
            out.append("%s(%s)" % (h, t))
    return out


def argument_texts():
    """Lists and odd spellings as the arguments of the header's macros: `cerastes_seq_of` forwards its `__VA_ARGS__` inside its expansion, the
    others take one argument (a list with a comma at the top level is rejected by the compilers and left out)."""
    lists = list(FIXED) + [a + s + b for a, s, b in itertools.product(["1", "f(x, y)", '"s  t"'], SEPS, ["2", "", "c  d"])]
    out = []
    for t in lists:
        for head in ("XS", "XSTR"):
            out.append("%s(cerastes_seq_of(int,%s))" % (head, t))
            out.append("%s( cerastes_seq_of( int , %s ) )" % (head, t))
    for t in FIXED + ATOMS:
        for head in ("XS", "XSTR"):
            out.append("%s(cerastes_old(%s))" % (head, t))
            out.append("%s(cerastes_seq_at(s,%s))" % (head, t))
            out.append("%s(cerastes_seq_len( %s ))" % (head, t))
            out.append("%s(cerastes_seq_take(%s,%s))" % (head, t, t))
    return out


def needed(text):
    used, work = set(), [text]
    while work:
        for name in re.findall(r"[A-Za-z_]\w*", work.pop()):
            if name in DEFS and name not in used:
                used.add(name)
                d = DEFS[name].split(None, 2)
                work.append(d[2] if len(d) > 2 else "")
    return "".join(ln + "\n" for name, ln in DEFS.items() if name in used)


ALL_DEFS = "#include <cerastes.h>\n" + "".join(v + "\n" for v in DEFS.values())


def native(items, mode, comp):
    """The lengths under one compiler; a text that it rejects is left out."""
    cpp = mode == "cxx"
    path = os.path.join(OUT, "nat_%s_%s.%s" % (mode, comp[0], "cpp" if cpp else "c"))
    exe = path + ".out"
    skip = set()
    for attempt in range(12):
        owner = {}
        with open(path, "w") as f:
            f.write("#include <stdio.h>\n" + ALL_DEFS)
            line = ("#include <stdio.h>\n" + ALL_DEFS).count("\n")
            for i, e in enumerate(items):
                if i in skip:
                    continue
                text = "static const char s%d[] = %s;\n" % (i, e)
                for k in range(text.count("\n")):
                    line += 1
                    owner[line] = i
                f.write(text)
            f.write("int main(void) {\n")
            for i in range(len(items)):
                if i not in skip:
                    f.write('    printf("%d %%u\\n", (unsigned)sizeof(s%d));\n' % (i, i))
            f.write("    return 0;\n}\n")
        limit = "-ferror-limit=0" if comp[0].startswith("clang") else "-fmax-errors=0"
        r = subprocess.run(comp + [limit, "-w", "-I", os.path.join(W, "include"), path, "-o", exe], capture_output=True, text=True)
        if r.returncode == 0:
            break
        bad = {owner[int(m)] for m in re.findall(re.escape(path) + r":(\d+):\d+: (?:fatal )?error", r.stderr) if int(m) in owner}
        if not bad:
            print(comp[0], "failed:\n" + r.stderr[:3000])
            sys.exit(1)
        skip |= bad
    else:
        sys.exit("%s: still failing" % comp[0])
    res = {}
    for ln in subprocess.run([exe], capture_output=True, text=True, check=True).stdout.splitlines():
        a, b = ln.split()
        res[int(a)] = int(b)
    return res


def front_end(items, mode, valid):
    cpp = mode == "cxx"
    src = os.path.join(OUT, "fe_%s.%s" % (mode, "cpp" if cpp else "c"))
    linemap = {}
    with open(src, "w") as f:
        f.write(ALL_DEFS)
        n = ALL_DEFS.count("\n")
        for i in valid:
            text = "char (*p%d)[sizeof(%s)] = 1;\n" % (i, items[i])
            for k in range(text.count("\n")):
                linemap[n + 1 + k] = i
            n += text.count("\n")
            f.write(text)
    env = os.environ
    inc = env["EDG_CLANG_INCL_SCRAPE" if cpp else "EDG_CLANG_CINCL_SCRAPE"]
    args = [FE, "--clang_version=" + env["EDG_CLANG_VER_SCRAPE"]] + ["--sys_include=" + d for d in inc.split(":") if d]
    args += ["--sys_include=" + env["CERASTES_INCLUDE_DIR"], "--c++20" if cpp else "--c23", "--error_limit=100000", src]
    r = subprocess.run(args, capture_output=True, text=True)
    fe = {}
    diag = r.stdout + r.stderr
    for block in diag.split("\n\n"):
        flat = re.sub(r"\n {10}", " ", block)
        m = re.search(r'", line (\d+)', flat)
        m2 = re.search(r'"char \(\*\)\[(\d+)\]"', flat)
        if m and m2 and int(m.group(1)) in linemap:
            fe[linemap[int(m.group(1))]] = int(m2.group(1))
    with open(os.path.join(OUT, "fe_%s.log" % mode), "w") as f:
        f.write(diag)
    return fe


def one(mode, i, text):
    ext = "cpp" if mode == "cxx" else "c"
    path = os.path.join(OUT, "one", "%s_%d.%s" % (mode, i, ext))
    with open(path, "w") as f:
        f.write("#include <cerastes.h>\n" + needed(text))
        f.write("unsigned long f(void)\n{\n    char b[sizeof(%s)];\n    return sizeof(b);\n}\n" % text)
    r = subprocess.run([BINARY, "verify", path, "--cerastes_verify_selftest=silicon_timeout"], capture_output=True, text=True, timeout=300)
    out = r.stdout + r.stderr
    if "Silicon did not finish" in out and "error #" not in out:
        os.unlink(path)
        return i, "accepted", ""
    if "#cerastes-" in out:
        os.unlink(path)
        return i, "refused", out.split("#cerastes-", 1)[1].split(":", 1)[0]
    return i, "other", out[:600]


def main():
    check_header()
    os.makedirs(os.path.join(OUT, "one"), exist_ok=True)
    cer, var = cerastes_texts(), variadic_texts()
    items = list(dict.fromkeys(cer + var + argument_texts()))
    bad_total = 0
    for mode in ("c", "cxx"):
        cpp = mode == "cxx"
        comps = (["g++-16", "-std=c++20"], ["clang++-21", "-std=c++20"]) if cpp else (["gcc-16", "-std=c23"], ["clang-21", "-std=c23"])
        gcc, clang = native(items, mode, comps[0]), native(items, mode, comps[1])
        valid = [i for i in range(len(items)) if i in gcc and i in clang]
        fe = front_end(items, mode, valid)
        with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
            res = {i: (v, why) for i, v, why in pool.map(lambda i: one(mode, i, items[i]), valid)}
        acc = [i for i in valid if res[i][0] == "accepted"]
        ref = [i for i in valid if res[i][0] == "refused"]
        oth = [i for i in valid if res[i][0] == "other"]
        wrong = [i for i in acc if not fe.get(i) == gcc[i] == clang[i]]
        differ = [i for i in valid if not fe.get(i) == gcc[i] == clang[i]]
        bad_total += len(wrong)
        print("== %s: %d texts, %d read by both compilers, %d read by the front end too; %d accepted, %d refused, %d other; %d differ, %d ACCEPTED AND WRONG"
              % (mode, len(items), len(valid), len(fe), len(acc), len(ref), len(oth), len(differ), len(wrong)))
        with open(os.path.join(OUT, "results_%s.tsv" % mode), "w") as f:
            for i in range(len(items)):
                f.write("%s\t%s\t%r\tfe %s\tgcc %s\tclang %s\n" % (res.get(i, ("invalid", ""))[0], res.get(i, ("", ""))[1], items[i],
                                                             fe.get(i), gcc.get(i), clang.get(i)))
        for i in wrong[:40]:
            print("  WRONG:", repr(items[i]), "fe", fe.get(i), "gcc", gcc[i], "clang", clang[i])
        for i in oth[:5]:
            print("  other:", repr(items[i]), res[i][1])
    print("total accepted and wrong:", bad_total)


if __name__ == "__main__":
    main()
