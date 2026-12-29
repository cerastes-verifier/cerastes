#!/usr/bin/env python3
"""The stale texts of questions 416 and 1966 (Commit 8, Part D): strings a user can see, in src/backend/encode.cpp and src/vir/check.cpp, that name a
finished or renamed session as the home of a form that stays refused, or that contradict what is accepted.  Apply to W only after Commit 7.

    stale_texts.py apply <checkout>            every old literal found exactly as often as stated, or nothing is written
    stale_texts.py rows <rej-out dir>...       the runs whose raw output holds an old text (tag and line stay)
    stale_texts.py selftest <checkout>         self-test literals that are part of an old text and not of its new one

Strings only, no comments.  The strings are written here as they stand in the source (backslash escapes included)."""
import re
import sys
from pathlib import Path

E = "src/backend/encode.cpp"
C = "src/vir/check.cpp"

# (file, count, old, new): `count` is how often the old literal stands in the file (identical literals at several sites)
PAIRS = [
    # ---- encode.cpp: a global array or a member named inside the quantifier's function (survey E 2017, 2630, 3384; E 2037, 2694, 3431, 3514)
    (E, 2, "a global array in the function of a quantifier (a global is read by name in code only; M4.5e1e2, decision 0061 item 4)",
     "a global array in the function of a quantifier (a global is read by name in code only; M8, decision 0061 item 4)"),
    (E, 2, "a global array in the function of a quantifier (0041 item 12: a global is read by name in code only; M4.5e1e2, decision 0061 item 4)",
     "a global array in the function of a quantifier (0041 item 12: a global is read by name in code only; M8, decision 0061 item 4)"),
    (E, 2, "an array member in the function of a quantifier (a member is read by name in code only; M4.5e1e2, decision 0061 item 4)",
     "an array member in the function of a quantifier (a member is read by name in code only; M8, decision 0061 item 4)"),
    (E, 1, "an array member of a structure value in the function of a quantifier (a member is read by name in code only; M4.5e1e2, decision 0061 item 4)",
     "an array member of a structure value in the function of a quantifier (a member is read by name in code only; M8, decision 0061 item 4)"),
    # ---- the pointer argument of a quantifier (E 27114, 27115): global arrays and member arrays are accepted since items 6 and 7
    (E, 1, "an element of a pointer argument of a quantifier that is not a bare pointer parameter of the contract (a loaded pointer, the result, a global: M8, decisions 0061 item 1 and 0065 item 10; `&a[c]`, `p + c` over a parameter are accepted)",
     "an element of a pointer argument of a quantifier that is none of: a bare pointer parameter of the contract (`&a[c]`, `p + c` over one too), a global array that is not `const` or an array member of scalars, each named itself (a loaded pointer, the result, a conditional, an element's address over a global or a member: M8, decisions 0061 item 1, 0065 item 10, 0082 items 6 and 7)"),
    (E, 1, "an element of a pointer argument of a quantifier that is not a pointer variable (not address-taken) or a named local array (a loaded pointer: M8; a structure's member: M4.5e3, decisions 0061 item 1 and 0065 item 10)",
     "an element of a pointer argument of a quantifier that is not a pointer variable (not address-taken), a named array or an array member of scalars named itself (`&a[c]` and `p + c` over one of the first two are accepted; a loaded pointer, a row, a conditional: M8, decisions 0061 item 1, 0065 item 10, 0082 item 6)"),
    # ---- a member read where the quantifier takes none: loop invariants and `check`s read members (Part F1b); what stays refused is `keeps`, a measure, a ghost value
    (E, 1, "a member read in the function of a quantifier in a loop invariant or a `check` (`p[i].x`, `p->x`: not built yet, decision 0082 item 2)",
     "a member read in the function of a quantifier here (`p[i].x`, `p->x`: read in a `requires`, an `ensures`, a loop invariant and a `check`; not in `CERASTES_KEEPS`, a measure or a ghost value: M8, decision 0082 item 2)"),
    # ---- arrays of arrays, typedef'd arrays of structures, depth 2 (survey E 24157; question 416's family)
    (E, 1, "an array used as a pointer that is not a named array (a string literal at a place item 10 of record 0075 does not list: M8; a row of an array of arrays used as a pointer, `m[i]`: M4.5e1e2, decision 0064 item 5)",
     "an array used as a pointer that is not a named array (a string literal at a place item 10 of record 0075 does not list: M8; a row of an array of arrays used as a pointer, `m[i]`: M8, decision 0064 item 5)"),
    (E, 1, " (an array of arrays reached through a typedef, an alias, `typeof`, `decltype` or a type operand: computed array types of aggregates are not read yet, M4.5e1e2c Part E, decision 0064 item 13)",
     " (an array of arrays reached through a typedef, an alias, `typeof`, `decltype` or a type operand: computed array types of aggregates are not read: M8, decision 0064 item 13)"),
    (E, 1, " (an array of structures that is not written with an array declarator on a local, a global, a `static` local or a member: a typedef or alias of one, `typeof`, an array compound literal's type: not built, Part E takes the typedef'd forms; decision 0064 item 1)",
     " (an array of structures that is not written with an array declarator on a local, a global, a `static` local or a member: a typedef or alias of one, `typeof`, an array compound literal's type: M8, decision 0064 item 1)"),
    (E, 1, "a nested braced list in an array initializer (an array of arrays: M4.5e1e2 (continuation), Part E, decision 0064 item 1)",
     "a nested braced list in an array initializer (an array of arrays: M8, decision 0064 item 1)"),
    (E, 1, "a structure value whose type has a leaf path of two or more index steps (a matrix member, an array member of structures whose elements have an array member) as a by-value parameter or result, a literal, a whole-structure copy or an initializer from an object: built by the next step of M4.5e1e2, decision 0064 item 12",
     "a structure value whose type has a leaf path of two or more index steps (a matrix member, an array member of structures whose elements have an array member) as a by-value parameter or result, a literal, a whole-structure copy or an initializer from an object: M8, decision 0064 item 12"),
    (E, 2, "a member that is an array of arrays (M4.5e1e2 (continuation), Part E, decision 0064 item 1)",
     "a member that is an array of arrays (M8, decision 0064 item 1)"),
    (E, 1, "a member of an element of anything but a pointer parameter to verified structures, a global or `static` array of structures or an array member of structures reached by members from a pointer parameter, a global or the result in a contract (a base read from memory, `p[e].a[j]`: decision 0064 items 7 and 14; Part D, Part E)",
     "a member of an element of anything but a pointer parameter to verified structures, a global or `static` array of structures or an array member of structures reached by members from a pointer parameter, a global or the result in a contract (a base read from memory, `p[e].a[j]`: M8, decision 0064 items 7 and 14)"),
    (E, 1, "an array compound literal of arrays, `(int[2][3]){...}` (not built: its element is a row, M4.5e1e2c Part E, decision 0064 item 1)",
     "an array compound literal of arrays, `(int[2][3]){...}` (its element is a row: M8, decision 0064 item 1)"),
    (E, 1, "an element of an array of structures whose declaration is not accepted (reported at its declaration: an element structure with an array member, an array of arrays or a typedef'd array of structures, M4.5e1e2 (continuation) Part E; an `owning` or marked member, M4.8; a `const` array this version does not build, M8; decision 0064 item 1)",
     "an element of an array of structures whose declaration is not accepted (reported at its declaration: an element structure with an array member, an array of arrays or a typedef'd array of structures, M8; an `owning` or marked member, M4.8; a `const` array this version does not build, M8; decision 0064 item 1)"),
    (E, 1, "an initializer list for an array of structures whose elements have an array member (depth 2, not built: M4.5e1e2c Part E, decision 0064 items 2 and 9)",
     "an initializer list for an array of structures whose elements have an array member (depth 2: M8, decision 0064 items 2 and 9)"),
    (E, 1, "a copy of a structure with an array member of arrays (M4.5e1e2 (continuation), Part E, decision 0064 item 1)",
     "a copy of a structure with an array member of arrays (M8, decision 0064 item 1)"),
    (E, 1, "a copy of a structure with an array member of structures whose elements have an array member (depth 2: M4.5e1e2 (continuation), Part E, decision 0064 item 1)",
     "a copy of a structure with an array member of structures whose elements have an array member (depth 2: M8, decision 0064 item 1)"),
    # ---- check.cpp (backstops; strings only)
    (C, 2, " carries array initial values (an array of arrays is M4.5e1e2's)", " carries array initial values (an array of arrays is M8's)"),
    (C, 1, " is an array or carries array initial values (an element with an array member is M4.5e1e2 part E)",
     " is an array or carries array initial values (an element with an array member is M8's)"),
    (C, 1, "' reads a range of structures (decision 0064 item 7: the rows of a `pure` function over structures are M4.5e1e2 part F)",
     "' reads a range of structures (decision 0064 item 7: the rows of a `pure` function over structures are M8's)"),
    (C, 1, "an element read under a quantifier whose pointer argument is not a pointer variable or a named local array, or `&a[c]` or `a + c` over one (record 0061 item 3, record 0065 item 10; a loaded pointer, a global or `static` array, a member is M8's, item 1)",
     "an element read under a quantifier whose pointer argument is not a pointer variable or parameter, a named array or an array member of scalars, or `&a[c]` or `a + c` over one of them (record 0061 item 3, record 0065 item 10, record 0082 items 6 and 7; a loaded pointer is M8's)"),
    (C, 1, "a read in the body of a quantifier that is not `p[e]` or `*p` of a pointer argument (record 0061 item 4: members and globals under a binder are M4.5e1e2's, Part F, and 0041 item 12's)",
     "a read in the body of a quantifier that is not `p[e]`, `*p` or a member of one, of a pointer argument (record 0061 item 4, record 0082 item 2: other members and globals under a binder are M8's, 0041 item 12)"),
    (C, 1, "a permission atom on an array member in a loop invariant, or a `live` of one (decision 0063 item 7: a written atom on a structure place with an array member is M4.5e1e2's)",
     "a permission atom on an array member in a loop invariant, or a `live` of one (decision 0063 item 7: a written atom on a structure place with an array member is M8's)"),
    (C, 1, "' is a pointer to a row (decision 0064 item 14: Part F)", "' is a pointer to a row (decision 0064 item 14: M8)"),
    # ---- the one self-test expectation that holds such a text, on the plan's text-only list (`e1e2e_rej_rowparam_of_a_pure_function`)
    ("src/viper/selftest_cases37.inc", 1, "is a pointer to a row (decision 0064 item 14: Part F)", "is a pointer to a row (decision 0064 item 14: M8)"),
]


def literal(text: str) -> str:
    return '"' + text + '"'


def unescape(text: str) -> str:
    return text.replace('\\"', '"').replace("\\\\", "\\")


def apply(checkout: str) -> int:
    files: dict[str, str] = {}
    problems = []
    for f, count, old, new in PAIRS:
        t = files.setdefault(f, (Path(checkout) / f).read_text(encoding="utf-8"))
        n = t.count(literal(old))
        if n != count:
            problems.append(f"{f}: found {n} times, expected {count}: {old[:90]}")
    if problems:
        print("\n".join(problems))
        print("stale_texts: STOP, nothing written")
        return 1
    for f, count, old, new in PAIRS:
        files[f] = files[f].replace(literal(old), literal(new))
    for f, t in files.items():
        (Path(checkout) / f).write_text(t, encoding="utf-8")
    print(f"stale_texts: {sum(c for _, c, _, _ in PAIRS)} literals replaced in {len(files)} files; run scripts/format.sh and build")
    return 0


def rows(dirs: list[str]) -> int:
    hits: dict[int, set[str]] = {}
    for d in dirs:
        for p in sorted(Path(d).glob("*.txt")):
            t = p.read_text(errors="replace")
            for i, (_, _, old, _) in enumerate(PAIRS):
                if unescape(old) in t:
                    hits.setdefault(i, set()).add(p.name)
    for i, (f, _, old, _) in enumerate(PAIRS):
        names = sorted(hits.get(i, ()))
        if names:
            print(f"pair {i} ({f.split('/')[-1]}) {old[:70]}...")
            for n in names:
                print("    " + n)
    print(f"stale_texts: {sum(len(v) for v in hits.values())} runs in {len(hits)} of {len(PAIRS)} texts")
    return 0


def selftest(checkout: str) -> int:
    found = 0
    olds = [(unescape(o), unescape(n)) for _, _, o, n in PAIRS]
    for p in sorted((Path(checkout) / "src" / "viper").glob("selftest*")):
        for no, line in enumerate(p.read_text(encoding="utf-8").split("\n"), 1):
            if line.lstrip().startswith("//"):
                continue
            for lit in re.findall(r'"((?:[^"\\]|\\.)*)"', line):
                s = unescape(lit)
                if len(s) >= 20 and any(s in o and s not in n for o, n in olds):
                    print(f"{p.name}:{no}: {s[:150]}")
                    found += 1
    print(f"stale_texts: {found} self-test literals are part of an old text and not of the new one")
    return 0


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "apply":
        sys.exit(apply(sys.argv[2]))
    if len(sys.argv) >= 3 and sys.argv[1] == "rows":
        sys.exit(rows(sys.argv[2:]))
    if len(sys.argv) == 3 and sys.argv[1] == "selftest":
        sys.exit(selftest(sys.argv[2]))
    sys.exit(__doc__)
