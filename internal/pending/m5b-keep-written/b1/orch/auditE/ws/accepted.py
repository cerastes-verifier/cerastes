# Which texts does a build of cerastes accept as an array bound, and does every accepted one have the same length in the front end, gcc and clang?
# Usage: . build/env.sh; python3 accepted.py <cerastes binary> [jobs]   (no prover: accepted means the run reached Silicon)
import concurrent.futures, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import compare as cmp  # DEFS, TEXTS

binary = sys.argv[1]
jobs = int(sys.argv[2]) if len(sys.argv) > 2 else 8

def lengths(mode):
    """gcc's and clang's lengths, from the programs that compare.py left."""
    ext = "cpp" if mode == "cxx" else "c"
    out = {}
    for comp in (["g++-16", "-std=c++20"], ["clang++-21", "-std=c++20"]) if mode == "cxx" else (["gcc-16", "-std=c23"], ["clang-21", "-std=c23"]):
        exe = os.path.join(HERE, "a.out")
        subprocess.run(comp + ["-w", os.path.join(HERE, "nat_%s.%s" % (mode, ext)), "-o", exe], check=True)
        res = {}
        for ln in subprocess.run([exe], capture_output=True, text=True).stdout.splitlines():
            p = ln.split(" ")
            res[int(p[0])] = int(p[1])
        out[comp[0]] = res
    return list(out.values())

def needed(text):
    """The definitions of compare.DEFS that `text` needs: a rule of the tool refuses some of the others."""
    defs = {re.match(r"#define (\w+)", ln).group(1): ln for ln in cmp.DEFS.splitlines() if ln.startswith("#define ")}
    used, work = set(), [text]
    while work:
        for name in re.findall(r"[A-Za-z_]\w*", work.pop()):
            if name in defs and name not in used:
                used.add(name)
                work.append(defs[name].split(None, 2)[2] if len(defs[name].split(None, 2)) > 2 else "")
    return "".join(ln + "\n" for name, ln in defs.items() if name in used)

def one(mode, i, text, want):
    ext = "cpp" if mode == "cxx" else "c"
    d = os.path.join(HERE, "one")
    os.makedirs(d, exist_ok=True)
    path = os.path.join(d, "%s_%d.%s" % (mode, i, ext))
    with open(path, "w") as f:
        f.write("#include <cerastes.h>\n" + needed(text))
        f.write("unsigned long f(void) CERASTES_ENSURES(r, r == %d)\n{\n    char b[sizeof(%s)];\n    return sizeof(b);\n}\n" % (want, text))
    r = subprocess.run([binary, "verify", path, "--cerastes_verify_selftest=silicon_timeout"], capture_output=True, text=True, timeout=300)
    out = r.stdout + r.stderr
    if "Silicon did not finish" in out:
        return i, "accepted", ""
    if "#cerastes-" in out:
        return i, "refused", out.split("#cerastes-", 1)[1].split(":", 1)[0]
    return i, "other", out[:600]

for mode in ["c", "cxx"]:
    items = cmp.lines(mode == "cxx")
    gcc, clang = lengths(mode)
    fe = {}
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for i, verdict, why in pool.map(lambda a: one(mode, *a), [(i, t, gcc[i]) for i, t in enumerate(items)]):
            fe[i] = (verdict, why)
    front = {int(a): int(b) for a, b in (ln.split() for ln in open(os.path.join(HERE, "fe_lengths_%s.txt" % mode)))}
    accepted = [i for i in fe if fe[i][0] == "accepted"]
    other = [(items[i], fe[i][1]) for i in fe if fe[i][0] == "other"]
    print("== %s: %d texts, %d accepted, %d refused, %d other" % (mode, len(items), len(accepted), len(items) - len(accepted) - len(other), len(other)))
    for o in other[:5]:
        print("  other:", o)
    with open(os.path.join(HERE, "accepted_%s.txt" % mode), "w") as f:
        for i, t in enumerate(items):
            f.write("%s\t%s\t%s\tgcc %d\tclang %d\n" % (fe[i][0], fe[i][1], repr(t), gcc[i], clang[i]))
    for i in accepted:
        if not front[i] == gcc[i] == clang[i]:
            print("  ACCEPTED AND WRONG:", repr(items[i]), "front end", front[i], "gcc", gcc[i], "clang", clang[i])
