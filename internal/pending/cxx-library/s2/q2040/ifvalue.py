#!/usr/bin/env python3
"""Step 5b: the value in `#if` of every object-like name whose expansion differs with no value computed, or whose value differs.
-> work/ifvalue.tsv: pair, name, unit, front end (T/F/error), compiler (T/F/error).  Only rows where they differ."""
import concurrent.futures, pickle, re
from common import *
import eval as ev


def unit_rank(u):
    return (u[1] != "", u[0] != "", len(u[0]), u)


def truth(spec, unit, names, tag):
    lang, fam, argv = spec
    src = WORK / "src" / f"{tag}.if.{'c' if lang == 'c' else 'cpp'}"
    head = unit_text(unit)
    base = head.count("\n")
    bad = set()
    for _ in range(20):
        live = [n for n in names if n not in bad]
        src.write_text(head + "".join(f"#if {n}\ncerastesT{i}\n#else\ncerastesF{i}\n#endif\n" for i, n in enumerate(live)))
        r = run([*argv, "-E", str(src)] if fam == "fe" else [*argv, "-E", "-P", "-fmax-errors=0" if argv[0].startswith("g")
                                                            else "-ferror-limit=0", str(src)])
        errs = ev.errors_at(fam, r.stderr + r.stdout if fam == "fe" else r.stderr, src.name)
        new = {live[(ln - base - 1) // 5] for ln in errs if 0 <= (ln - base - 1) // 5 < len(live) and ln > base}
        if not new:
            break
        bad |= new
    out = {n: "error" for n in bad}
    for m in re.finditer(r"cerastes([TF])(\d+)\b", r.stdout):
        out[live[int(m.group(2))]] = m.group(1)
    src.unlink()
    return out


def main():
    rs = readers()
    T = pickle.loads((WORK / "agg.pickle").read_bytes())
    jobs = {}
    for n, d in T.items():
        for pair, st in d.items():
            for s in ("text", "value", "type+value", "type", "text-error"):
                if s in st and st[s]["rec"] and not st[s]["rec"]["fn"]:
                    u = min(st[s]["units"], key=unit_rank)
                    jobs.setdefault((pair, u), []).append(n)

    def one(item):
        (pair, u), names = item
        tag = f"if-{pair[0]}-{pair[1]}-{(u[1] or 'none').replace('/', '_')}-{(u[0] or 'none').replace('/', '_')}"
        a = truth(rs[pair[0]], u, names, tag + "-f")
        b = truth(rs[pair[1]], u, names, tag + "-c")
        return [(pair, n, u, a.get(n, "?"), b.get(n, "?")) for n in names if a.get(n, "?") != b.get(n, "?")]

    with open(WORK / "ifvalue.tsv", "w") as f, concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        for rows in pool.map(one, sorted(jobs.items())):
            for pair, n, u, a, b in rows:
                f.write(f"{pair[0]}:{pair[1]}\t{n}\t{u[0]}\t{u[1]}\t{a}\t{b}\n")
    print("jobs", len(jobs))


if __name__ == "__main__":
    main()
