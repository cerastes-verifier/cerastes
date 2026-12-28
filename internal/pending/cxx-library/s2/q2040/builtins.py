#!/usr/bin/env python3
"""Step 2: the macros no listing shows (__has_include, __FILE__, __has_feature, ...).  Every identifier of the reserved shape
that occurs as a string in a compiler's binary or in the front end's, plus every name of the step-1 dumps, is asked with
`#ifdef` in each reader, with no include.  -> work/builtins.pickle = {reader: set of names for which #ifdef is true}."""
import concurrent.futures, pickle, re, subprocess
from common import *

SHAPE = re.compile(rb"(?:__[A-Za-z0-9_]+|_[A-Z][A-Za-z0-9_]*)$")


def binary_strings(path):
    out = subprocess.run(["strings", "-n", "3", path], capture_output=True, check=True).stdout
    return {s.decode() for s in out.split(b"\n") if SHAPE.match(s) and len(s) < 60}


def prog(cc, name):
    return subprocess.run([cc, f"-print-prog-name={name}"], capture_output=True, text=True, check=True).stdout.strip()


def candidates():
    bins = [prog("gcc-16", "cc1"), prog("g++-16", "cc1plus"), prog("gcc-15", "cc1"), prog("g++-15", "cc1plus"),
            "/usr/lib/llvm-21/bin/clang", env["CERASTES_FE"]]
    import glob
    bins += sorted(glob.glob("/usr/lib/llvm-21/lib/libclang-cpp.so*"))[:1]
    names = set()
    for b in bins:
        names |= binary_strings(b)
    for p in sorted((WORK / "dump").glob("*.pickle")):
        _, res = pickle.loads(p.read_bytes())
        for d in res.values():
            if not isinstance(d, str):
                names |= set(d)
    return sorted(n for n in names if not n.startswith("__builtin_") and n not in ("__VA_ARGS__", "__VA_OPT__", "defined", "and", "and_eq", "bitand", "bitor", "compl", "not", "not_eq", "or", "or_eq", "xor", "xor_eq"))


def main():
    names = candidates()
    print("candidates", len(names))
    text = "".join(f"#ifdef {n}\nq {n!s} q\n#endif\n" for n in names)
    # the name inside the block is macro-expanded, so print its index instead
    text = "".join(f"#ifdef {n}\ncerastesB{i}\n#endif\n" for i, n in enumerate(names))
    res = {}
    for reader, (lang, fam, argv) in readers().items():
        src = WORK / "src" / f"builtins-{reader}.{'c' if lang == 'c' else 'cpp'}"
        src.write_text(text)
        r = run([*argv, "-E", str(src)])
        assert r.returncode == 0, (reader, first_error(r.stderr or r.stdout))
        res[reader] = {names[int(i)] for i in re.findall(r"cerastesB(\d+)", r.stdout)}
        print(reader, len(res[reader]), flush=True)
    (WORK / "builtins.pickle").write_bytes(pickle.dumps(res))


if __name__ == "__main__":
    main()
