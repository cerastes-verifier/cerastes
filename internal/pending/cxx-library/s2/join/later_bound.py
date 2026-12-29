#!/usr/bin/env python3
"""later_bound.py (the difference stands in an array bound, `sizeof(char[sizeof(..)])`; else later.py <binary dir> <out dir> <jobs>: library traits in a LATER contract (record 0084 C7, question 2039).  The first
declaration says `sizeof(..X<int>..)`, the definition repeats it with `X<decltype(hh(int{}, 1))>`: the front end holds both for
int, clang++-21 reads char.  Every trait spelling of traits.py, plain and inside compound types, where a value or an overload
shows the difference.  A row: trait, wrapper, g++ value, clang++ value, verdict under libstdc++, verdict under libc++."""
import concurrent.futures
import os
import re
import subprocess
import sys
from pathlib import Path

B, D, jobs = Path(sys.argv[1]), Path(sys.argv[2]), int(sys.argv[3])
D.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, CERASTES_FE=str(B / "cerastes-fe"), TMPDIR=str(D))
here = Path(__file__).resolve().parent
src = (here / "traits.py").read_text()
g = {"X": "@X@", "E": "@E@"}
exec(src[src.index("traits = {}"):src.index("ptr = {")], g)
traits = g["traits"]

decls = ("#include <type_traits>\nint hh(char*, int);\nchar hh(long, long);\nenum EA : int { ea };\nenum EB : char { eb };\n"
         "EA he(char*, int);\nEB he(long, long);\nstruct S { int m; };\n")


def result_type(name, b):
    if name == "remove_const(of const&)":
        return f"const {b}&"
    if name == "remove_reference(of const&)":
        return f"const {b}"
    n = name[:-2] if name.endswith("_t") else name
    return {"add_const": f"const {b}", "add_volatile": f"volatile {b}", "add_cv": f"const volatile {b}",
            "add_lvalue_reference": f"{b}&", "add_rvalue_reference": f"{b}&&", "add_pointer": f"{b}*",
            "make_unsigned": f"unsigned {b}", "make_signed": f"signed {b}"}.get(n, b)


# wrapper -> (the parameter type of `pick` over the alias C, the argument over the written type @)
wrappers = {
    "plain": (None, None),
    "int(*)(T)": ("int (*p)(@)", "(int (*)(@))nullptr"),
    "T(*)(int)": ("@ (*p)(int)", "(@ (*)(int))nullptr"),
    "T S::*": ("@ S::*p", "(@ S::*)nullptr"),
    "int(S::*)(T)": ("int (S::*p)(@)", "(int (S::*)(@))nullptr"),
    "T(&)[2]": ("@ (&p)[2]", "*(@ (*)[2])nullptr"),
    "T*": ("@* p", "(@*)nullptr"),
    "T const&": ("@ const& p", "*(@ const*)nullptr"),
    "T[3]": ("@ (*p)[3]", "(@ (*)[3])nullptr"),
    "int(T)&": ("int (&p)(@)", "*(int (*)(@))nullptr"),
    "int(T) in a trait": ("int (*p)(@)", "(std::add_pointer<int(@)>::type)nullptr"),
    "T(int) in a trait": ("@ (*p)(int)", "(std::add_pointer<@(int)>::type)nullptr"),
    "template argument: T in conditional": ("int (*p)(@)", "(std::conditional<true, int (*)(@), int>::type)nullptr"),
}


def expr(trait, wrapper, written):
    if wrapper == "plain":
        e = f"sizeof(*({written})nullptr)" if trait.startswith("add_pointer") else f"sizeof({written})"
    else:
        e = f"sizeof(pick({wrappers[wrapper][1].replace('@', written)}))"
    return f"sizeof(char[{e}])"


def one(item):
    i, trait, wrapper = item
    enum = trait.startswith("underlying_type")
    t1 = traits[trait].replace("@X@", "int").replace("@E@", "EA")
    t2 = traits[trait].replace("@X@", "decltype(hh(int{}, 1))").replace("@E@", "decltype(he(int{}, 1))")
    head = decls
    if wrapper != "plain":
        p = wrappers[wrapper][0]
        head += (f"using CI = {result_type(trait, 'int')};\nusing CC = {result_type(trait, 'char')};\n"
                 f"int pick({p.replace('@', 'CI')});\nchar pick({p.replace('@', 'CC')});\n")
    e1, e2 = expr(trait, wrapper, t1), expr(trait, wrapper, t2)
    main = D / f"m{i}.cpp"
    main.write_text("#include <cstdio>\n" + head + f'int main() {{ std::printf("%d %d", (int){e1}, (int){e2}); }}\n')
    vals = []
    for cc in ("g++-16", "clang++-21"):
        exe = D / f"m{i}.{cc}"
        c = subprocess.run([cc, "-std=c++20", "-w", "-o", str(exe), str(main)], capture_output=True, text=True)
        vals.append("err" if c.returncode else subprocess.run([str(exe)], capture_output=True, text=True).stdout)
        exe.unlink(missing_ok=True)
    # a difference: both take the program's text, the first declaration's value is 4, the second's differs in one compiler
    shows = any(v.startswith("4 ") and v != "4 4" for v in vals) or (vals.count("err") == 1 and "4 4" in vals)
    out = {"libstdc++": "-", "libc++": "-"}
    if shows:
        p = D / f"t{i}.cpp"
        p.write_text("#include <cerastes.h>\n" + head + f"int f(int n) CERASTES_ENSURES(r, r == (int){e1});\n"
                     f"int f(int n) CERASTES_ENSURES(r, r == (int){e2}) {{ return 4; }}\n")
        for lib in out:
            r = subprocess.run([str(B / "cerastes"), "verify", p.name, "--std=c++20", f"--stdlib={lib}",
                                "--cerastes_verify_selftest=silicon_timeout"], cwd=D, env=env, capture_output=True,
                               text=True, timeout=600)
            text = r.stdout + r.stderr
            if r.returncode == 3 and "did not finish within 0 seconds" in text:
                out[lib] = "ACCEPTED"
            else:
                m = re.search(r"error #?([\w-]+)", text)
                out[lib] = m[1] if m else f"rc={r.returncode}"
    return str(i), trait, wrapper, vals[0], vals[1], out["libstdc++"], out["libc++"]


items = [(i, t, w) for i, (t, w) in enumerate((t, w) for t in traits for w in wrappers)]
with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
    res = list(pool.map(one, items))
(D / "result.tsv").write_text("\n".join("\t".join(r) for r in res) + "\n")
tested = [r for r in res if r[5] != "-"]
acc = [r for r in tested if "ACCEPTED" in (r[5], r[6])]
print(len(traits), "spellings;", len(res), "programs;", len(tested), "where a compiler differs;", len(acc), "of them accepted")
from collections import defaultdict
silent = sorted(set(traits) - {r[1] for r in tested})
print("no difference anywhere (left out):", silent)
for lib, k in (("libstdc++", 5), ("libc++", 6)):
    by = defaultdict(list)
    for r in acc:
        if r[k] == "ACCEPTED":
            by[r[2]].append(r[1])
    for w, ts in by.items():
        print(f"ACCEPTED {lib} [{w}] {len(ts)}: {', '.join(ts)}")
refusals = defaultdict(int)
for r in tested:
    for v in (r[5], r[6]):
        refusals[v] += 1
print("verdicts:", dict(refusals))
