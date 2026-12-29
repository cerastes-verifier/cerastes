import concurrent.futures, os, re, subprocess, sys
from pathlib import Path
S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s2")
D = S / "edg-backend-J/traits2-m2"
B = S / "edg-backend-J/frozen2"
env = dict(os.environ, CERASTES_FE=str(B / "cerastes-fe"), TMPDIR=str(D))
X = "decltype(hh(int{}, 1))"
E = "decltype(he(int{}, 1))"
traits = {}
for n in ("remove_const", "remove_volatile", "remove_cv", "remove_reference", "remove_cvref", "add_const", "add_volatile", "add_cv",
          "decay", "type_identity", "add_lvalue_reference", "add_rvalue_reference", "make_unsigned", "make_signed", "remove_pointer",
          "remove_extent", "remove_all_extents", "common_type", "remove_reference"):
    traits[n] = f"std::{n}<{X}>::type"
    traits[n + "_t"] = f"std::{n}_t<{X}>"
for n in ("remove_const", "remove_reference"):
    traits[n + "(of const&)"] = f"std::{n}<const {X}&>::type"
traits["add_pointer"] = f"std::add_pointer<{X}>::type"
traits["add_pointer_t"] = f"std::add_pointer_t<{X}>"
traits["remove_pointer(X*)"] = f"std::remove_pointer<{X}*>::type"
traits["remove_extent(X[3])"] = f"std::remove_extent<{X}[3]>::type"
traits["conditional"] = f"std::conditional<true, {X}, int>::type"
traits["conditional_t"] = f"std::conditional_t<true, {X}, int>"
traits["enable_if"] = f"std::enable_if<true, {X}>::type"
traits["enable_if_t"] = f"std::enable_if_t<true, {X}>"
traits["underlying_type"] = f"std::underlying_type<{E}>::type"
traits["underlying_type_t"] = f"std::underlying_type_t<{E}>"
ptr = {"add_pointer", "add_pointer_t"}
places = {
    "T(0)": "    return (int)sizeof(@(0));\n",
    "T{0}": "    return (int)sizeof(@{0});\n",
    "cast": "    return (int)sizeof(static_cast<@>(0));\n",
    "decltype(T(0))": "    decltype(@(0)) v = 0;\n    return (int)sizeof(v);\n",
    "member": "    struct S { @ m; };\n    return (int)sizeof(S);\n",
    "array": "    @ a[1] = {0};\n    return (int)sizeof(a);\n",
    "overload": "    @ v = 0;\n    return pick(v);\n",
}
keep = ["remove_const", "remove_const_t", "add_const", "decay", "decay_t", "type_identity", "remove_reference", "common_type",
        "remove_extent", "enable_if", "make_unsigned", "underlying_type_t", "conditional", "underlying_type"]
traits = {k: traits[k] for k in keep}
decls = ("#include <type_traits>\nint hh(char*, int);\nchar hh(long, long);\nenum EA : int { ea };\nenum EB : char { eb };\n"
         "EA he(char*, int);\nEB he(long, long);\nint pick(int) { return 4; }\nint pick(char) { return 1; }\nint pick(unsigned) { return 4; }\nint pick(unsigned char) { return 1; }\n")


def body(trait, place):
    t = traits[trait]
    b = places[place]
    if trait in ptr:
        if place == "sizeof":
            return f"    return (int)sizeof(*({t})nullptr);\n"
        return f"    using P = {t};\n    P p = nullptr;\n    return (int)sizeof(*p);\n" if place == "alias" else None
    return b.replace("@", t)


def one(item):
    i, trait, place = item
    b = body(trait, place)
    if b is None:
        return None
    base = D / f"t{i}"
    src = base.with_suffix(".cpp")
    src.write_text("#include <cerastes.h>\n" + decls + "int f()\n    CERASTES_ENSURES(r, r == 4)\n{\n" + b + "}\n")
    main = D / f"m{i}.cpp"
    main.write_text("#include <cstdio>\n" + decls + "int f()\n{\n" + b + '}\nint main() { std::printf("%d", f()); }\n')
    vals = []
    for cc in ("g++-16", "clang++-21"):
        exe = D / f"m{i}.{cc}"
        c = subprocess.run([cc, "-std=c++20", "-w", "-o", str(exe), str(main)], capture_output=True, text=True)
        vals.append("err" if c.returncode else subprocess.run([str(exe)], capture_output=True, text=True).stdout)
        exe.unlink(missing_ok=True)
    out = {}
    for lib in ("libstdc++", "libc++"):
        p = subprocess.run([str(B / "cerastes"), "verify", src.name, "--std=c++20", f"--stdlib={lib}",
                            "--cerastes_verify_selftest=silicon_timeout"], cwd=D, env=env, capture_output=True, text=True, timeout=300)
        text = p.stdout + p.stderr
        if p.returncode == 3 and "did not finish within 0 seconds" in text:
            out[lib] = "ACCEPTED"
        else:
            m = re.search(r"error #?([\w-]+)", text)
            out[lib] = m[1] if m else f"rc={p.returncode}"
    return trait, place, vals[0], vals[1], out["libstdc++"], out["libc++"]


items = [(i, t, p) for i, (t, p) in enumerate((t, p) for t in traits for p in places)]
with concurrent.futures.ThreadPoolExecutor(10) as pool:
    res = [r for r in pool.map(one, items) if r]
(D / "result.tsv").write_text("\n".join("\t".join(r) for r in res) + "\n")
bad = [r for r in res if (r[4] == "ACCEPTED" or r[5] == "ACCEPTED") and (r[2], r[3]) != ("4", "4") and (r[2], r[3]) != ("err", "err")]
print(len(res), "programs;", len(bad), "accepted though a compiler reads otherwise")
from collections import defaultdict
g = defaultdict(list)
for r in bad:
    g[(r[0], r[2], r[3], r[4] == "ACCEPTED", r[5] == "ACCEPTED")].append(r[1])
for (t, gv, cv, a, b), pl in sorted(g.items()):
    print(f"{t}: g++={gv} clang={cv} libstdc++={'acc' if a else 'ref'} libc++={'acc' if b else 'ref'} places={','.join(pl)}")
