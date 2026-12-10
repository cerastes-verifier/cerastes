# Audit A2r (M4.5f3 session 1): scoped re-read of the fixes for Audits A and AL — soundness-auditor report

(Saved by the orchestrator from the auditor's hand-back, 2026-12-10 ~21:00 UTC; agent a5d2fc7dbecad8be5. Probes copied
from `/tmp/claude-1000/a2r/` into `build/m4.5f3/s1/audit-a2r/` (`c/` 117 C probes, `v/` 42 `.vpr`, `out/`, runners).)

**Verdict: 0 blocking, 3 should-fix, 6 notes.** No wrong "verified" for a C program. SF1 and SF2 do what the briefing
asked on every probe Audit A listed, and the excusal still admits what record 0074 item 2 admits. One lint fix (S2) made
the lint accept a shape that snapshot AL refused. Start 20:42:09 UTC, end 20:59 UTC (17 of 30 minutes). Audit worktree
at `82f34be6` = `refs/tmp/f3-a2`; `build/cerastes` sha256 `ecf20840…` = `frozen/a2/cerastes`. Every run gated, at most 4
at a time; nothing written in any worktree.

## Should-fix

**1. The S2 fix skips every `requires` that holds an `hva_` word, not only one that applies an `hva_` ghost**
(`scripts/lint_viper.py:16610`). The skip is `HVA_WORD_RE.search(text) is not None`, before the range checks;
`hva_line_problem` is reached only when the line applies a ghost declared in the file (`hva_re`, `:13687`; dispatch
`:13723-13725`), so a clause whose only `hva_` word is a formal's name is judged by neither. Regression against AL [R]:
`v/w05b_rename_range_00` (`requires sq_in(hva_s__0, 0, 0)` in `pf_seq_sum__1__wf`, the formal renamed `hva_s__0`): AL
refuse, A2 accept; `w05d_rename_range_u8` (range 0..255 against the function's `int` line): AL refuse, A2 accept;
`x2_row_range_00` (a row that holds only under [0, 0], range [0, 0]): AL refuse, A2 accept, Silicon VERIFIED;
`x1_row_true_range` accepted by both, FAILS at the row; `x3_row_range_00_plain_name` (the encoder's name `p_s__0`)
refused by both. Not closed by either: `w05c` (a conjunct beside the range), `y3` (`requires sq_in(res, …) &&
(sq_len(sq_one(hva_n__0)) == 7)` in `pf_fill__0__wf`), `y2` (the same false fact in an ordinary `m__wf`), `y4`; `y5`
(`y3` with `p_n__0`) refused by A2. Why not blocking: no C program reaches it: the encoder names formals `p_<name>__<k>`
(`src/vir/lower.cpp:86`), and in all 10118 files of `build/m4.5f3/s1/a2/vpr` every `hva_` word is an application of a
`hva_…__pf_/pg_…_pre|post` ghost [R, grep]. Fix: skip only when the clause applies a declared `hva_` ghost (the
dispatcher's own test), or refuse an `hva_`-prefixed formal in any head; twins: a formal named `hva_s` with range 0,0,
and one with a conjunct.

**2. SF1 is bypassed when the program redeclares the header's routines** (`src/backend/annotation_checks.cpp:2779-2780`).
Probes [R], each with a header-only type in code: `c/r01_predeclared_code.c` (C, the four routines declared before the
include): accepted, verified; `c/r02_redeclared_after_code.c`, `r08…` (C++, redeclared after the include): accepted,
`r02` verified; `c/r06…` (C++, only `_len_` redeclared): only `cerastes_seq_new_` reported; `c/r07_defined_after.c` (the
user defines `_new_` and `_len_` after the include): accepted in both modes. Still refused: a plain redeclaration after
the include in C (`r02`, `r08`), a block-scope redeclaration (`r05`, `r09`). Why not blocking: the same class as SF1;
only unevaluated positions escape; evaluated calls are refused by name whatever the declaration (`u02`, `u05`, on a and
a2), and the redeclared routines are refused in annotations in the mode where the code bypass works (`r03` C, `r04` C++:
`call_in_annotation`). It contradicts the record's new sentence. Fix: decide the four by name alone in R4a, as the body
walk already does, or list the limit. Not determined: why a C++ redeclaration moves `decl_position` and a C one does not.

**3. A `noexcept` lookalike is still read as a sequence (C++)** (`src/backend/encode.cpp`, `seq_shape`, about
`:4593-4636`). `typedef int (*nq)(struct cerastes_seq_tag_ *) noexcept;` is another type in C++17 and later; `seq_shape`
never looks at the exception specification. Probes [R]: `c/q07_noexcept_fn_xx.c` accepted on a and a2;
`c/q13_noexcept_built_xx.c` (a hand-written `(nq)cerastes_seq_new_(1, 5)` passed to a `pure` function) verified;
`c/q14_noexcept_overload_xx.c` verified (the two overloads stay apart). Same class and severity as SF2; no wrong verdict
known; predates the fix. Fix: refuse a routine type with an exception specification, or record it. Not determined:
other function-type properties (language linkage, GNU type attributes).

## Notes

- N1. SF2 is stricter in C than the type system: `int (*)(struct cerastes_seq_tag_ * const)` and `* restrict` are the
  same type as `cerastes_seq(int)` but are refused in C (`q05`, `q06`, `q11`: `pure_function`); `q06` verifies in C++.
  Fail-closed, mode-dependent.
- N2. `cerastes_seq(const int)` verifies in both modes on a and a2 (`q08`): the element's qualifier is ignored; predates
  the fix. Not determined whether record item 1 admits it.
- N3. Thirteen runs failed on frozen/a2 (the test-mutator's log); the auditor examined `seq_lookalike_const.c`
  (`pure_function`, not the guessed tag), `seq_rows_in_indices.c` and `seq_rows_in_measures.c` (neither an SF1
  over-refusal). [The test-mutator corrected all nine files as question-160 corrections of new tests.]
- N4. SF1 changes the diagnostic of programs that were already refused (the auditor's probes `g04`, `g06`, … get two
  `spec_call_in_code` errors in place of another tag; an already-reported line can gain an error). The corpus
  comparison (no base rejection line changed) was not reproduced by the auditor.
- N5. Three positions give R4a no routine node and are refused by another rule: an array designator (`g16`, M8), a
  class template's non-type argument (`x03`), a local enumeration (`g36`).
- N6. The body walk refuses a user's own routine by name, in evaluated code (`u02`, `u05`); same on a and a2,
  fail-closed, not from this fix.

## The four attacks

(1) SF1: held, except should-fix 2. Audit A's probes on a2 give two `spec_call_in_code` each; `t5_hdr_typeof_seq_code`
one; `d1_preexisting_r4a` still accepted. Further positions all refused on a2 (globals', results', parameters',
members' types, a bit-field width, `static_assert`, a `case` label, `alignof`, `sizeof(type)`, a cast type, `_Generic`,
enumerators, a C23 enum base, a compound literal, `alignas`, `typeof_unqual`, a local typedef, a prototype, the
`__builtin_*` forms, `__attribute__((aligned))`, `offsetof`, an `extern` declaration, an unused struct, dead arms; in
C++ `decltype`, the `noexcept` operator, template arguments, requires-clauses, aliases, trailing return types, `if
constexpr`, concepts, `constexpr` variables, unevaluated lambdas). The excusal still admits (verified both modes):
header-only nesting three deep in every annotation position and a `pure` body (`e01`), through user macros (`e02`),
`?:` and parentheses (`e03`), `cerastes_old(*p)` as an `_of` element (`e04`), `cerastes_old_value(getter)` inside
operands (`e05`), a getter inside operands (`e08`). A user's own routine is not a specification routine by name in R4a
(`u01`, `u03`, `u06` accepted, as on a).
(2) SF2: held for the qualifiers (should-fix 3 beside it); `const cerastes_seq(int)` and typedefs still accepted.
(3) The lint: S1 held (membership refused in every probe; a scan of all 14,479 `.vpr` of `a2/vpr` and `a2/selftest`:
no mismatching line outside the block); S2 is should-fix 1. All 144 `seq_*.vpr` of `a2/vpr` lint clean on A2.
(4) Nothing else changed: four files between f3-a and f3-a2.

## Not reproduced

The full `test_lint_viper.py`; the lint's source-mutation battery; the full-corpus lint; the edg-backend's proof runs.
