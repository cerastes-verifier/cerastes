#!/usr/bin/env python3
"""Every public (non-reserved) macro of the C library's and the compilers' headers that the front end and a compiler both define:
its spelling as `#` gives it (after one indirection), per header.  -> work/spelling.tsv: name, header, lang, pair, fn, facts,
front end's text, compiler's text.  facts: any of `first` / `last` (the first or last token differs: what a paste sees),
`tokens` (the token sequence differs), `space` (only the white space differs), `empty`, `paren` (starts with `(` on one side),
`commas` (another number of top-level commas)."""
import concurrent.futures, pickle, re, sys
from common import *
import eval as ev
from dump import TOKEN, DEF, norm

C_STD = """assert.h complex.h ctype.h errno.h fenv.h float.h inttypes.h limits.h locale.h math.h setjmp.h signal.h stdalign.h
stdarg.h stdatomic.h stdbit.h stdbool.h stdckdint.h stddef.h stdint.h stdio.h stdlib.h stdnoreturn.h string.h strings.h
tgmath.h threads.h time.h uchar.h wchar.h wctype.h iso646.h""".split()
CXX_STD = """cassert cctype cerrno cfenv cfloat cinttypes climits clocale cmath csetjmp csignal cstdarg cstddef cstdint cstdio
cstdlib cstring ctime cuchar cwchar cwctype limits type_traits version""".split()


def public(n):
    return not n.startswith("_") and not n.upper().startswith("CERASTES_") and not n.startswith("VLIBC_")


def one(job):
    reader, (lang, fam, argv), h = job
    ext = "c" if lang == "c" else "cpp"
    tag = f"sp-{reader}-{h.replace('/', '_')}"
    src = WORK / "src" / f"{tag}.{ext}"
    src.write_text(f"#include <{h}>\n")
    r = run([*argv, "--list_macros", str(src)] if fam == "fe" else [*argv, "-dM", "-E", str(src)])
    if r.returncode != 0:
        return reader, h, None
    defs = {m.group(1): norm(m) for m in map(DEF.match, r.stdout.split("\n")) if m and public(m.group(1))}
    head = (f"#include <{h}>\n#define CERASTES_S(...) #__VA_ARGS__\n#define CERASTES_X(...) CERASTES_S(__VA_ARGS__)\n")
    base = head.count("\n")
    names, bad = sorted(defs), set()
    for _ in range(12):
        live = [n for n in names if n not in bad]
        src.write_text(head + "".join(f"cerastesM{i}x CERASTES_X({ev.invocation(n, defs[n])}) cerastesE{i}x\n"
                                      for i, n in enumerate(live)))
        r = run([*argv, "-E", str(src)] if fam == "fe" else [*argv, "-E", "-P", str(src)])
        errs = ev.errors_at(fam, r.stderr + r.stdout if fam == "fe" else r.stderr, src.name)
        new = {live[ln - base - 1] for ln in errs if 0 <= ln - base - 1 < len(live)}
        if not new:
            break
        bad |= new
    body = "\n".join(x for x in r.stdout.split("\n") if not x.startswith("#"))
    out = {n: (defs[n].startswith("("), None) for n in names}
    for m in re.finditer(r'cerastesM(\d+)x\s*("(?:\\.|[^"\\])*")\s*cerastesE\1x', body, re.S):
        n = live[int(m.group(1))]
        out[n] = (out[n][0], bytes(m.group(2)[1:-1], "utf-8").decode("unicode_escape"))
    src.unlink()
    return reader, h, out


def facts(a, b):
    ta, tb = TOKEN.findall(a), TOKEN.findall(b)
    out = []
    if a != b and ta == tb:
        return ["space"]
    if ta != tb:
        out.append("tokens")
        if (ta[:1] != tb[:1]):
            out.append("first")
        if (ta[-1:] != tb[-1:]):
            out.append("last")
        if bool(ta) != bool(tb):
            out.append("empty")
        if (ta[:1] == ["("]) != (tb[:1] == ["("]):
            out.append("paren")

        def commas(t):
            d, c = 0, 0
            for x in t:
                d += x in "([{" and len(x) == 1
                d -= x in ")]}" and len(x) == 1
                c += x == "," and d == 0
            return c

        if commas(ta) != commas(tb):
            out.append("commas")
    return out


def main():
    rs = readers()
    c_heads = sorted(set(C_STD) | set(libc_headers()) | set(compiler_headers()))
    cxx_heads = sorted(set(CXX_STD) | set(C_STD))
    jobs = [(r, s, h) for r, s in rs.items() for h in (c_heads if s[0] == "c" else cxx_heads)]
    res = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        for reader, h, out in pool.map(one, jobs):
            res[(reader, h)] = out
    with open(WORK / "spelling.tsv", "w") as f:
        for fe, cc in PAIRS:
            lang = rs[fe][0]
            for h in (c_heads if lang == "c" else cxx_heads):
                a, b = res.get((fe, h)), res.get((cc, h))
                if a is None or b is None:
                    continue
                for n in sorted(a.keys() & b.keys()):
                    (fn, x), (_, y) = a[n], b[n]
                    if x is None or y is None:
                        if x != y:
                            f.write(f"{n}\t{h}\t{fe}\t{cc}\t{int(fn)}\tno-text\t{x}\t{y}\n")
                        continue
                    if x != y:
                        f.write(f"{n}\t{h}\t{fe}\t{cc}\t{int(fn)}\t{','.join(facts(x, y))}\t{x}\t{y}\n")
    print("jobs", len(jobs))


if __name__ == "__main__":
    main()
