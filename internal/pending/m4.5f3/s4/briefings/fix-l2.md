# M4.5f3 session 4: Part L's fix round after Audit L (build `l2`): every role

Read with `build/m4.5f3/s4/briefings/common.md` and your role's section. **Audit L** (Fable,
`build/m4.5f3/s4/auditor-report-2.md`; probes `build/m4.5f3/s4/audit-l/p/`) read Part L at the snapshot
`refs/tmp/f3-s4-snap-l1` (frozen build `build/m4.5f3/s4/frozen/l1/`): one blocking finding, four should-fix, notes.
Record 0074 items 13, 16 and 18 as amended today are the rule (item 13: the lemma macro's anchor).

**The blocking finding and the owner's fix (Q-s4-3):** tokens written before `CERASTES_LEMMA(...)`
(`__attribute__((constructor))`, `[[gnu::constructor]]`, `alignas(8)`, `__attribute__((mode(QI)))`, `extern "C"`, ...)
bound to the ghost attribute-declaration for cerastes and, because the macro and its `;` were nothing to another
compiler, to the NEXT real declaration natively: Audit L's `p/k/k01.c` verifies and its gcc and clang builds exit 2.
The fix: **`CERASTES_LEMMA(G)` expands, in both readings, to a file-scope static assertion first, then (under cerastes
only) `[[cerastes::ghost(G)]];`** — so any prefix binds to the static assertion in both readings. The orchestrator
wrote that form out by hand (`build/m4.5f3/s4/probes/anchor/`): cerastes (frozen `l1`) reads the lemma after it and
verifies with every prefix (EDG ignores a prefix on a static assertion silently: fail safe), and g++ refuses
`__attribute__((constructor))`, `[[gnu::constructor]]` and `alignas(8)` before it while `extern "C"` changes nothing.

**Order:** the edg-backend changes `include/cerastes.h` and `src/backend`; the il-analyst writes the lemma marker
line in `lower.cpp`; then ONE build `l2` (the edg-backend builds when both say done); the test-mutator and the
lint-owner work on `l2`. Part M's files are set aside (do not touch `src/driver`, `scripts/run_tests.py` beyond what
your section says).

## edg-backend ("edg-backend-l4"; files: `include/cerastes.h`, `src/backend`, `internal/encoding.md`, `internal/il-inventory.md`; share 1)

Predecessor's state: `build/m4.5f3/s4/edg-backend-l3-state.md`, reports `edg-backend-l3-report-1.md`, `-2.md`.
1. **The header:** `CERASTES_LEMMA(...)` as above, under `__CERASTES__` and in the native branch alike, with the
   spelling each language mode needs (`static_assert` in C++ and C23; `_Static_assert` where `static_assert` is not a
   keyword; the message text "cerastes lemma"); measure every C and C++ mode the header supports with gcc and clang
   under `-Wall -Wextra -Wpedantic -Werror` (natively, `-U__CERASTES__`) and say what the header does below C11 and
   C++11. The rest of the header unchanged. Check that a file-scope static assertion changes nothing else in `cerastes
   verify` and in `--cerastes_walk` (the IL walker listing of a lemma program).
2. **Should-fix 2:** a lemma local used in its own initializer (`int x = x + 1;`, `int *q = q;`) is an internal error
   today (`encode.cpp` near 29177: the variable goes into `cx_.rejected_vars` before its initializer is read): refuse it
   as in an ordinary function (`unsupported_declaration`, "a local variable used in its own initializer").
3. **Should-fix 3:** step 1 does not scan a lemma call's arguments in an ordinary function (`mark_ghost_values`,
   `annotation_checks.cpp` near 4457: marks them exempt and continues); scan them as ghost initializers and lemma-body
   call arguments are scanned, so `CERASTES_GHOST(lem(x++))` gets the same tag as `CERASTES_GHOST(int g = x++)`.
4. **Should-fix 4 (a):** the note of a lemma's contract clause ("this is the postcondition", "this is the requirement
   of ...") points at the `CERASTES_LEMMA(` line; give it the clause's own line, as an ordinary function's (Audit L's
   `p/b/b06.c`, `p/c/c20.c`, `c21.c`, control `c22.c`).
5. **Note 6:** the sweep's set of read routines is filled at the top of the run loop (`encode.cpp` near 38820), before
   the reader decides; fill it where a lemma is accepted.
6. **Note 10:** `internal/il-inventory.md`, Part L's table, row "`if`/`else`": an unbraced arm is a
   compiler-generated `stmk_block` holding the statement (Audit L's `p/il/i01.il`, `i02.il`), in C23 and C++20.
7. **Optional, if cheap:** one error per refused form where several print today (`constexpr` 2, `consteval` 3, `=
   delete` 3, a declarator `[[noreturn]]` 2); say which you did.
Then, when the il-analyst's marker is in, build once, cut `build/m4.5f3/s4/frozen/l2/` (sha256 beside), and run on it:
Audit L's `p/k/`, `p/j/` programs (every prefix: verified or refused by cerastes, and the native compile of each with
gcc and clang: list which compile) and its should-fix probes (`p/m/`, `p/w/`, `p/b/b06.c`); the proofs into
`build/m4.5f3/s4/l2/`: `scripts/regen_vpr.py` + `vprdiff.py` against `build/m4.5f3/s4/l1-orch2/vpr` (only the lemma
tests' Viper may change: the marker line; list every changed file), the VIR self-test against
`build/m4.5f3/s4/l1-orch/selftest` (only the 25 `lemma_*` cases' marker line), `rejections.py --base` +
`rejtexts.py` against `build/m4.5f3/s4/l1/` (only lemma tests change), `cmpwalk.py`, `--check-headers`, the format
check on your files, the GCC 15 compile. Report 1 (the header measurement) as soon as it exists; report 2 at the end.

## il-analyst ("il-analyst-m"; files: `src/vir`, `src/viper`; share 3)

Predecessor's state `build/m4.5f3/s4/il-analyst-l2-state.md`. **Task 1 (now):** the lint needs to identify a lemma's
method positively: in `lower.cpp`'s `function()` (near 31980, the line `// C/C++ function `<c_name>``), write for a
lemma (`f.lemma`) `// C/C++ lemma `<c_name>`` instead, on the lemma's method only (not its `__wf` method); no other
program's Viper changes. Compile-check (clang++-21, g++-15), format, tell the orchestrator (report 1), do not build
(the edg-backend builds `l2`). **Task 2 (when the orchestrator says Commit 6 is cut): Part M's VIR row**, from
`build/m4.5f3/s4/briefings/part-m.md` ("il-analyst").

## lint-owner ("lint-owner-2"; files: `scripts/lint_viper.py`, `scripts/viper_tokens/`, their tests, `scripts/testdata/`; share 1)

Predecessor's state `build/m4.5f3/s4/lint-owner-state.md` and report `build/m4.5f3/s4/lint-owner-report-1.md` (the
rules are built against the marker `// C/C++ lemma `<c_name>``, which the il-analyst now writes). **The owner of this
session (the orchestrator) approves both widenings your predecessor proposed**, each built as positive identification
with its mutation battery and twin, and each read by an audit before Commit 6: (1) the guard-copy exception for `sq_in(X,
lo, hi) ? pf(X) : d` when `X` is the `pf_` argument's text whatever it is (the limit pinned in `internal/notes/s9.md`;
`lemma_loop_sum_dispose` and its twin); (2) G4 admits `assert PRIOR ==> (perm(P(a)) > none)` when `PRIOR` is built of
guarded getter units and the ghost grammar and the conclusion is the held row of an instance one of those units reads
(`lemma_nodes_count_values` and its three twins), with the record 0070 framing-row rule and `lint_pg_applications`
agreeing. Then, on `l2`'s regeneration (the orchestrator gives the directory): both lint commands 0 problems over all
of it and over `l2`'s VIR self-test; the differential against the base lint (`git show 3e70c9cc:scripts/lint_viper.py`)
over the base's Viper, the self-test and the new files: 0 newly refused; the three test files pass;
`scripts/testdata/part_l` regenerated from `l2`'s own output (no hand edit). Report 1, then hand back.

## test-mutator ("test-mutator-l3"; files: `tests/` (Part L's `lemma_*` files and new pins), the harness's header probe and a new self-test class in `scripts/test_run_tests.py`; share 5)

Predecessor's state `build/m4.5f3/s4/test-mutator-l2-state.md`, reports `test-mutator-l2-report-1.md` to `-3.md`.
Note: Part M's one line in `scripts/test_run_tests.py` is set aside; do not re-add it.
1. **The prefix pins** (the owner's Q-s4-3): in the harness's header probe class (`SequenceHeaderPedanticTests` or a
   sibling in `scripts/test_run_tests.py`), one native compile per prefix kind that MUST FAIL with gcc and clang (C23
   and C++20, `-U__CERASTES__`): `__attribute__((constructor))`, `[[gnu::constructor]]`, `alignas`/`_Alignas`,
   `__attribute__((mode(QI)))`, `[[noreturn]]`, `[[deprecated]]`; and controls that must COMPILE: no prefix,
   `extern "C"` (C++), `__extension__`. Plus **the sibling check**: expand every macro of `<cerastes.h>` both ways
   (`-D__CERASTES__` through the front end's or gcc's `-E`, and natively) and compare the tokens outside `[[...]]`:
   equal for every macro.
2. **Audit L's finding 5 pins** (`build/m4.5f3/s4/auditor-report-2.md` §2 item 5, probes in `audit-l/p/`): a lemma in a
   system header (R2), a body outside the verified file (R9), an attribute on a lemma's local, an enumeration and a
   `_BitInt` parameter or local, a lemma with a reserved library name (`p/e/e01.c`), the address of a parameter
   taken, a lemma local used in its own initializer (should-fix 2; the expected tag `unsupported_declaration`).
3. **Note 8, pinned as accepted** (a deviation the orchestrator records): Audit L's `p/l/l07.c` (a lemma whose
   contract holds the member atom `cerastes_owns(n->value)` of an owning-field node, called where the caller holds the
   instance) as a must-verify, with `p/l/l10.c` as its must-fail twin.
4. **After the build `l2`:** re-probe note 9 (`x ?: 2` and a compound literal in a lemma-call argument, Audit L's
   `p/d/d07.c`, `d013.c`, `p/g/g09.c`) and report what `l2` does; if the edg-backend removed repeated errors, correct the
   affected pins (question 160, reason in the header); then one `run_tests.py` run of every Part L file and the new pins
   on `l2`, `-j 5`, then `scripts/test_run_tests.py` (whole), `--check-headers`. Report 1 when the drafts exist, report 2
   after the run.
