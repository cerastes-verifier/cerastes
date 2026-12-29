#!/usr/bin/env python3
"""Step 1: every reader's macro table after every unit.  usage: dump.py [-j N] [--opt=-O2 ...] [--tag NAME] [--readers a,b]
Front end: --list_macros; compilers: -dM -E.  -> work/dump[-tag]/<reader>.pickle = (defs list, {unit: {name: def id} | error str}).
A definition is "(params) body" or " body", tokens separated by one blank."""
import concurrent.futures, pickle, re, sys
from common import *

TOKEN = re.compile(r'(?:u8|[uUL])?"(?:\\.|[^"\\])*"|(?:u8|[uUL])?\'(?:\\.|[^\'\\])*\'|\.?\d(?:[eEpP][+-]|\'?[A-Za-z0-9_.])*'
                   r'|[A-Za-z_$][A-Za-z0-9_$]*|<<=|>>=|<=>|->\*|\.\.\.|##|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[+\-*/%&|^]=|\.\*|\S')
DEF = re.compile(r"#define ([A-Za-z_$][A-Za-z0-9_$]*)(\(([^)]*)\))?(?: (.*))?$")


def norm(m):
    params = "" if m.group(2) is None else "(" + ",".join(
        x.strip().replace("__VA_ARGS__...", "...") for x in m.group(3).split(",")) + ")"
    return params + " " + " ".join(TOKEN.findall(m.group(4) or ""))


def one(job):
    reader, (lang, fam, argv), u = job
    src = unit_file(lang, u)
    r = run([*argv, "--list_macros", str(src)] if fam == "fe" else [*argv, "-dM", "-E", str(src)])
    if r.returncode != 0:
        return reader, u, first_error(r.stderr or r.stdout)
    defs = {}
    for line in r.stdout.split("\n"):
        m = DEF.match(line)
        if m:
            defs[m.group(1)] = norm(m)
    return reader, u, defs


def main():
    args = sys.argv[1:]
    jobs = int(args[args.index("-j") + 1]) if "-j" in args else 3
    opt = [a.split("=", 1)[1] for a in args if a.startswith("--opt=")]
    tag = args[args.index("--tag") + 1] if "--tag" in args else ""
    out = WORK / ("dump" + ("-" + tag if tag else ""))
    out.mkdir(parents=True, exist_ok=True)
    (WORK / "src").mkdir(parents=True, exist_ok=True)
    rs = readers(opt)
    if "--readers" in args:
        rs = {k: rs[k] for k in args[args.index("--readers") + 1].split(",")}
    U = {lang: units(lang) for lang in ("c", "cpp")}
    for lang, us in U.items():
        for u in us:
            f = unit_file(lang, u)
            if not f.exists():
                f.write_text(unit_text(u))
    print("units", {k: len(v) for k, v in U.items()}, flush=True)
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        for reader, spec in rs.items():
            p = out / f"{reader}.pickle"
            if p.exists():
                continue
            ids, table, res = {}, [], {}
            for _, u, d in pool.map(one, [(reader, spec, u) for u in U[spec[0]]]):
                if isinstance(d, str):
                    res[u] = d
                    continue
                enc = {}
                for n, s in d.items():
                    i = ids.get(s)
                    if i is None:
                        i = ids[s] = len(table)
                        table.append(s)
                    enc[sys.intern(n)] = i
                res[u] = enc
            p.write_bytes(pickle.dumps((table, res), protocol=pickle.HIGHEST_PROTOCOL))
            print(reader, "units", len(res), "failed", sum(isinstance(x, str) for x in res.values()), flush=True)


if __name__ == "__main__":
    main()
