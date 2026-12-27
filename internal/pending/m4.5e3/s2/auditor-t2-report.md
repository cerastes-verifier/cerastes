# Re-read of the lowering fix, f1 8af7c046ed -> f2 750e51fedb (Opus): PASSED. UNSOUND: none. BLOCKING: none. Two should-fix (tests), one note.
`src/` differs in `src/vir/lower.cpp` alone; no inhale, assume or axiom is added. T = S/auditor-t2 (`p/` programs, `out/` Viper and logs, `cmp.py`, `gen.py`).

## SHOULD-FIX
**1. `keep_head` does not test what its header says** (claim 4; `tests/memory/negative/forall_struct_facts_wrong.c:70-77`, row L72). It should pin fact (d)'s interval over `reads_range(p + 1, n - 1)`, but its
`ensures` has no quantifier over `p`, so `p` has no `_post` ghost and `f__wf` has NO fact (d) (read in the emitted text: only facts (a) and (c); the condition is in the (d) loop, `lower.cpp` about 41430). It fails
whatever the interval is. Fix: add `cerastes_forall(x_pos, p + 1, n - 1)` to the `ensures`, before the clause over `q`: `T/p/w1_keep_head_post.c`. Run: `division-by-zero` at its `ensures`. With the
interval's lower bound planted as `offset_of(p)` (`T/out/w1_plant.vpr`) Silicon verifies it: a real carrier. The twin `keep_tail` does have the fact, with `+ 1`.
**2. Two framing sites that a source CAN state have no must-verify and no must-fail test** (invariant 2, the ground on which question 1979 removed the other two): a global structure's atom (`reads(g) && p == &g`,
disjunct `loc(GB_g(), 0)`) and an atom behind a loaded pointer (`reads(*s->h) && p == s->h`). None of the 78 emitted files (session tests and examples in C, `fqm_*`) has a one-slot test on either; a cell atom
of another formal (`q == p`) stands in one file only, as a disjunct that nothing needs. The rules behave: `T/p/v1_ok.c` and `T/p/v3_bad.c` (`glob_*`, `globx_*`, `load_*`, `star_*`, `ostar_*`) can be taken over.

## NOTE
**3. The reason given in question 1979 is too wide.** "Taking an address ... refused in contracts" (also record 0082 item 4 and `encoding.md`, "an address"): `p == &g` and `r == &p[i]` are accepted
(`tests/memory/formal_pointee_given.c:11`, `ptr_spec_struct_values.c:15`). Refused are a MEMBER's address, an array's decay, and an element's address over anything but a pointer parameter. The conclusion stands.

## The claims
1. **Held.** 41 programs that try to state an alias into a larger object or an array of structures, all refused, some already at a declaration: `&g.t`, `&o->t`, `&(*o).t`, `&o[0].t`, `&g[0]`, `&o->v[0]`, `o->v + 1`, `&*o->v`, casts, a difference, `?:`, a second formal, a quantifier's
   argument, a `pure` function, constant pointers and holders, C++ `constexpr`, reference, base class. Every named site still frames: 10 functions verify (`v1_ok.c`), their 13 wrong twins each give `permission` at their
   row (`v3_bad.c`; two also give an older `lifetime` row), and with a too strong `ensures` each of the 10 fails (`v2_vac.c`: no vacuity).
2. **Held.** The `?:` chain and the `f__wf` row use one list `ds`, so a dropped disjunct only strengthens the row. f1 against f2 on 316 programs (Audit T's, the session's tests and examples, mine): the same
   diagnostics and exit codes, 162 texts equal, 13 differ in order only, 141 refused by both, 0 other.
3. **Held.** By reading, the set of leaves is the same and only rows are touched (not the clause, not classes with empty paths). 31 lines in the 13 programs and 21 self-test files differ, each equal after sorting the sets.
4. **Held but for issue 1.** The six changed or new must-fail files give exactly their rows. `keep_inner`, `keep_tail`, `grow`, `need`, `caller_top` verify (copied into `v2_vac.c`, `struct H` renamed).

## Covered and not
- 12 verifier runs, the limit. One was an accident: a first emission started Silicon outside `memrun` for its 5 s limit (the tool ignores `SILICON_JAR`). Nothing of mine is left running.
- Not covered: V-0 against the base (still running), the lint, `v1` to `v3` and the six tests in C++20 mode, the must-verify files as they stand, plants for the other new rows (read only, or taken from `carriers-3.md`),
  the `strcpy` and `atoms` tests, the pages.
