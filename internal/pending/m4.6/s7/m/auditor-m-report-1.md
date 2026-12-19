# Audit M (M4.6 session 7): Part M's code, record 0075 item 17 with ARGV_LIVE

Auditor: soundness-auditor, read-only. Start 04:44 UTC, report written 05:08 UTC (inside the 45-minute box).
Subject: `git diff 98316ff2 refs/tmp/m4.6-s7-m`, binaries `$S/frozen/m/` (SHA256 file checked: all three OK; the
`src/` tree id of `$S/audit-m-wt` is 717ed52b..., the README's; the worktree's HEAD is `refs/tmp/m4.6-s7-m`).
W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, S = $W/build/m4.6/s7,
P = /tmp/claude-1000/s/069860729182/scratchpad/am (every probe, log and Viper file of this audit).

## Verdict: PASS. No blocking item.

No program was found for which a wrong verdict is possible. Three should-fix items (fail closed, or a missing
test), nine notes.

## Should fix

1. **A measure on `main(int argc, char **argv)` reaches the checker's backstop, with a false text.**
   `src/vir/check.cpp` `entry()` (the `form` text, about lines 1352-1418 of the snapshot); the missing refusal belongs in
   `src/backend/encode.cpp` `give_main_entry_args` (about 6747-6788).
   Program `$P/r/a30_decreases.c`:
   `int main(int argc, char **argv) CERASTES_DECREASES(argc) { return argc - argc; }`
   Run (`$S/frozen/m/cerastes verify ... --cerastes_verify_selftest=silicon_timeout`): exit 2,
   `line 3: error #cerastes-unsupported_expression: the entry function 'main' has parameters other than `int argc,
   char **argv`, or does not hold the one `reads_range(argv, argc + 1)` clause (record 0075 item 17)`.
   Fail closed, but it is the one user form I found that reaches the backstop (question 4 asks that none does): the
   text is untrue of this program, it prints the synthetic clause to the user, and the comment above `entry()` calls
   every failure there "an inconsistency of the encoder". The parameterless twin (`$P/r/b01_dec_void.c`) gets the
   proper text ("a `requires` or a measure on the entry function"). On the base binary the same program was accepted
   as an ordinary function. No C test pins it (`marej_decreases` pins the backstop only). Fix: an encoder refusal at
   the clause with its own text, and a `main_args_reject_decreases.c`.

2. **Four of go-m item 2's backstop cases are missing, and il-analyst-m2's report 1 says "Every go-m 2 case is
   there".** `src/viper/selftest_cases71.inc`: no `marej_*` case builds a synthetic-looking clause with a third
   operand (`c != nullptr`), with `string_atom`, or with `implicit_atom`, and none makes the entry a `predicate`
   (`grep -n "string_atom\|implicit_atom\|predicate" selftest_cases71.inc`: no line; every `range_atom(` call in the
   file has five arguments). The checks exist (`entry_args_clause`: `a.c != nullptr || a.amount != 0 ||
   a.string_atom || a.implicit_atom`; `entry()`: `!m->predicate`) but a mutant that drops any of the four survives the
   self-test. The 35 cases that exist are the other ones go-m lists.

3. **The second site of the disjunct has no test** (invariant 2). `src/vir/lower.cpp` `struct_ptr_uses` (about line
   20023 of the snapshot) gains `|| ARGV_LIVE(block_of(leaf))`; none of the 57 `main_args_*` tests and none of the 39
   `ma_*` cases holds a structure (`grep -l struct` over both: nothing). The site behaves in my probes, which can be
   the tests: must fail `$P/q3/q3_e.c` (a freed heap pointer in a structure, copied in `main`:
   `q3_e.c:12: error: lifetime: uses `x.p` after the object it points to may have ended`); must verify
   `$P/q3/q3_j.c` (`argv[1]` through a structure copy, a global, a heap cell and back: its first `check` holds, the
   `check(false)` after it fails at L22).

## Notes

1. Record against code: item 17 (c) lists "an `ensures` of `main` that names `argv`" among the forms refused
   `unsupported_declaration`; the code, `internal/encoding.md` and `main_args_reject_ensures_argv.c` say
   `unsupported_annotation` at the clause. Item 17's first paragraph still says `argv[i][j]` is `permission`; the
   runs and the tests give `out-of-bounds` and `permission` for the direct form (`permission` alone for `*s`).
2. A user diagnostic names the synthetic range: `$P/q3/x3_keep.c` (a callee keeps `reads_range(v, n + 1)`, then
   `main` loops): `x3_keep.c:17: error: permission: this loop begins without the permission to every element of
   `argv[0..argc + 1)``. Fail closed and readable; "never printed" holds for the Viper (below).
3. The marker refusal's text says "on a parameter of main" also for a marker on the function
   (`CERASTES_OWNING int main(int argc, char **argv)`, `$P/r/e10_owning_fn.c`).
4. `auto main(int argc, char **argv) { ... }` (C++, ill-formed by [basic.start.main]; EDG accepts it) is the entry
   (`$P/r/c14_auto.cpp`). Harmless (the deduced type is `int`), and not new: the base binary accepts `auto main()`
   too (`$P/r/h03_auto_void.cpp`).
5. `names_formal` (encode.cpp) stops at depth 200 and answers false; `mentions_formal` (check.cpp) has no limit: an
   `ensures` naming `argv` below depth 200 would reach the backstop (fail closed). Not reproduced.
6. The backstop wants a signed 8-bit `char` (`check.cpp` `entry()`): on a target with unsigned plain `char` every
   `main(int, char **)` would stop there (fail closed). Not determined: whether cerastes is ever configured so.
7. Rows not word for word in C23 5.1.2.3.2 (2): the array's own liveness share (row 10) and that its cells are
   initialized (row 8). Both are needed to read `argv[argc]` at all; Audit M0 accepted them; I agree.
8. No `doc/` page is in this diff (invariant 8 is per milestone; for the close, not this round).
9. An array bound written on a prototype is reported at the definition's line, where there is none
   (`$P/r/h01_lines.c`: the bound is on line 3, the refusal names line 5). A C line, but not the offending one.

## The seven questions

**1. Nothing beyond C23 5.1.2.3.2 (2).** Regenerated `$P/out/v_gl.c.vpr` (globals, a read-only array, a pointer
global, a literal). `program_start(p_argc__0: Int, p_argv__1: Ref)` ends with exactly 13 argument rows after the
globals' and literals' rows: the range of `argc`; `0 <= argc`; `argv != null`; WF of `argv`; `offset_of(argv) +
(argc + 1) <= len(block_of(argv))`; the two quantified shares (`v_ptr_schar`, `d_ptr_schar`) at `write / 2` over
`argc + 1` cells; the flags; WF of each value (`offset <= len`, not `<`); `acc(lvloc(block_of(argv)).lv, write / 2)`;
`argv[argc] == null`; non-null below `argc`; `ARGV_LIVE(block_of(argv[k]))` below `argc`. Nothing about the
characters, about `argc < INT_MAX`, or about the strings' blocks being distinct. `ARGV_LIVE` is declared with no
axiom. The diff adds no inhale, assume or axiom (grep of the added lines: comments and one message only); 127 emitted
Viper files scanned (my probes and the 80 `main_args_*` files of `$S/m/vpr`): no `inhale`/`assume`; every line naming
`ARGV_LIVE` is the declaration, the trusted comment, `program_start`'s last row or an `assert` use row inside
`f_main__N`. The trusted methods are `program_start` and the existing allocation, `malloc` and `free` ones.

**2. Vacuity.** `CERASTES_CHECK(false)` after `program_start` fails in each: globals `$P/v_g.c` (L8), a literal
`$P/v_l.c` (L7), both with a read-only array and a pointer global `$P/v_gl.c` (L11), the same as C++
`$P/v_gl_cxx.cpp` (L11); and after a passing chain in `q3_j.c` (L22).

**3. The premises.**
(i) The row is on every code comparison of two pointers I tried: `if`, `?:`, `!`, a call argument, a `return` under
an `ensures`, `while` and `for` conditions, a `check`, C and C++ (`q3_a.c`, `q3_a_cxx.cpp`, `q3_b.c`, `g1_callarg.c`,
`g2_return.c`, `g3_loopcond.c`, `q3_j.c`; the count of rows in each Viper file equals the count of comparisons with
no null literal). Each is `pointer-comparison` for `argv[0]` against a heap pointer, a one-past-the-end local pointer
and `argv[1]`. A conversion to an integer or to `void *` is refused (`q3_c.c`, exit 2). The premise carries weight:
deleting the one row from `q3_a`'s Viper (`$P/mut/q3_a_norow.vpr`) makes Silicon verify a use after `free`
("finished verification successfully in 6.59s"); 4 C tests and 3 `ma_cmp_*` cases pin the row.
(ii) A `requires` on the entry is refused in every spelling tried (the macro, `CERASTES_PRE`, the attribute, on an
earlier or later redeclaration, a string atom); a loop invariant's `==` is proved, not assumed (`q3_k.c`: `lifetime`
at L17). A bodiless user function with a contract stays trusted as before (the record says so).
(iii) 123 entry-with-arguments programs scanned: one `program_start` call each, in `f_main__N`, with the entry's own
formals (`p_argc__0, p_argv__1`; `p_arg__0, p_arg__1` unnamed; the user's names otherwise), followed directly by
`amt_0 := write / 2`; no `requires` row on the entry.
Blocks that end: a freed pointer (`q3_g.c`, `q3_k.c`, the tests), a freed pointer in a structure (`q3_e.c`), a
callee's local leaked through an out parameter (`q3_f.c`: `lifetime` at L14) all fail. Another method: a callee that
loads a global holding `argv[0]` (`q3_h.c`), one that returns or compares its parameters (`q3_i.c`: `lifetime` in
both callees), one that asks `cerastes_live(s)` (`q3_d.c`: `permission` at the call; the amount passed is
`perm(...) / 2`, which is `none`) all fail; a lambda and a reference are refused.

**4. The refusals.** 54 C and 21 C++ forms plus 23 contract and marker forms (`$P/r/`, logs `$P/rout/`): every
non-entry parameter list of the global `main` is refused at its line (`unsupported_declaration`, or the front end's
own error); `n::main`, a `main` in an unnamed namespace and a bodiless `main(int, char **)` are ordinary; accepted as
the entry: typedefs, `const int`, `char **const`, `argv[const]`, `register`, attributes, a trailing return type,
`noexcept`, `extern "C"`. A call of `main` and its address are refused. An `ensures` atom (on `argv` or on a global),
an `ensures` naming `argv` (under `old`, through other parameter names on another declaration, in `CERASTES_POST`)
and a marker on either declaration are refused. The 28 runs the 15 `main_args_reject_*` headers call for give their
tag and line. The one form that reaches the backstop is should-fix 1.

**5. Byte identity.** Own regeneration with `$S/frozen/m/cerastes`: every 9th entry of `$S/base/vpr/MANIFEST`, 1344
files (200 of the sources hold a `main(`): 1344 identical, `.vpr` and `.map` (two need the `vlibc_source_fixture`
hook and were run from `$W`). Also `diff -rq $S/base/vpr $S/m/vpr` (edg-backend-base's full regeneration, my diff):
only `MANIFEST`, `.regen.lock` and the 160 new `main_args_*` files. The self-test of the frozen binary: "4665
lowering cases written, 1319 rejection cases checked, 0 problems"; against `$S/base/st` only 78 new `ma_*` files.

**6. Audit M0's note 2.** The C program cannot exist: `char *const tbl[2]`, `const char *const names[2]`, an
`extern` one, a block-scope `static` one, `constexpr` in C++, a `const` pointer scalar, a `const` structure and a
`const` array of structures are each refused (`unsupported_type` / `unsupported_declaration`, `$P/q6/d01` to
`d12`). A non-`const` `char *tbl[2]` is held at full `write`, so the branch `argv == tbl` is unreachable in the
model, as it is in C (`$P/q6/d14_alias.c`: the `check(false)` inside the branch passes, the one after it fails at L9).

**7.** Each fails (`$P/q7/`): a store to `argv[0]` and to `argv[argc]` (`permission`), `free(argv)` and
`free(argv[0])` (`invalid-free`), a write and a read of `*s` with `s = argv[0]` (`permission`), an owning local
given `argv[0]` (`permission`). `strlen(argv[1])` and `strcmp(s, "-v")` are refused (`string`).

## Reproduced, and not

Reproduced: the freeze's hashes and tree id; the self-test's totals and its identity with the base; the byte
identity on my sample; 28 rejection pins; `main_args_count.c` (c23) and `main_args_step.c` (c++20) verified,
`main_args_cmp_argv1.c` `pointer-comparison` at L13.
Not reproduced: il-analyst-m2's "Every go-m 2 case is there" (false for four cases, should-fix 2).
Not run by me: the 39 `ma_*` cases through Silicon; the other 54 `main_args_*` tests (test-mutator-m's); the lint
(out of scope).
Not got to: a predicate loop in the entry (known); the internal check of a range place with a literal and a loop
(known). A block-scope declaration of `main` with a third parameter is refused at its line (`$P/r/h02_block_decl.c`).

Machine use: 31 verifier runs, at most three at a time, each under `setsid -w timeout 300`; none timed out; no
process of mine is left (`ps` checked). Nothing was written outside `$P`.
