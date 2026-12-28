#!/usr/bin/env python3
"""The value probe's second half (the planning of the C++ library row, 2026-12-26).

    asserts.py <values.cpp> <values.<compiler>.out> <out.cpp>

`values.cpp` prints one line per value (`sizeof T = n`, `alignof T = n`, `value E = n`, `noexcept E = n`,
`same A , B = n`).  This writes a translation unit that states each printed line as a static assertion named by its
row ("R<n>"), with the probe's own includes, aliases and local declarations.  Read the result with a compiler
(`-fsyntax-only -ferror-limit=0`) and with the front end: a row whose assertion fails in one and not in the other is
a value on which they differ.  A row that fails in every reader is a run-time value (the program printed what
`__builtin_memcmp` gave at run time; the assertion is evaluated at compile time).
"""
import sys


def main(values_cpp: str, printed: str, out_cpp: str) -> int:
    src = open(values_cpp).read()
    head = "\n".join(l for l in src.split("int main()")[0].splitlines() if not l.startswith("#define "))
    lines = src.splitlines()
    first = [k for k, l in enumerate(lines) if l.strip().startswith("std::string s; std::string_view sv;")][0]
    decls = "\n".join(lines[first:first + 3])  # the probe's three lines of local declarations
    rows = []
    for n, row in enumerate(open(printed).read().splitlines()):
        kind, rest = row.split(" ", 1)
        expr, val = rest.rsplit(" = ", 1)
        if kind == "sizeof":
            rows.append(f'    static_assert(sizeof({expr}) == {val}, "R{n}");')
        elif kind == "alignof":
            rows.append(f'    static_assert(alignof({expr}) == {val}, "R{n}");')
        elif kind == "value":
            rows.append(f'    static_assert((long long)({expr}) == {val}LL, "R{n}");')
        elif kind == "noexcept":
            rows.append(f'    static_assert(noexcept({expr}) == {val}, "R{n}");')
        elif kind == "same":
            a, b = expr.rsplit(" , ", 1)
            rows.append(f'    static_assert(std::is_same_v<{a}, {b}> == {val}, "R{n}");')
        else:
            raise SystemExit(f"row {n}: unknown kind {kind!r}")
    open(out_cpp, "w").write(head + "\nint probe()\n{\n" + decls + "\n" + "\n".join(rows) + "\n    return 0;\n}\n")
    print(f"{out_cpp}: {len(rows)} rows")
    return 0


if __name__ == "__main__":
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    sys.exit(main(*sys.argv[1:]))
