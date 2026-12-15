# Audit D (M4.5f3 session 5): the user pages — auditor report 3

Snapshot `refs/tmp/f3-s5-snap-b` = 045a02e0, doc diff against fe215dc8. Binaries: the audit worktree's `build/`
(frozen `a`, with rule R10). Elapsed: about 15 minutes of the 30. [R] = reproduced by a run; [I] = inferred from
the record or the source.

## Verdict

**No blocking finding.** No page tells a user that something is verified, allowed or harmless where the tool or
record 0074 says otherwise in the unsafe direction, with one exception that is older than this diff (finding 1: a
file-scope attribute-declaration is accepted where `verifying.adoc` says foreign attributes are rejected). **Five
should-fix findings** (1 to 5), all wrong tags, wrong rule text or an omitted limit; every wrong statement about
the tool errs towards the tool being stricter than the page, except finding 1. **Seven notes.**

All 24 included examples behave as their `expect:` lines say, in C23 and in C++20 (identical output in both
modes), and all four `console` blocks of the tutorial chapter match a run byte for byte.

## Should fix

1. **A file-scope attribute-declaration with a foreign attribute is accepted; the page says it is rejected, and no
   page lists the limit** (record 0074 item 13, "older than this record", M5b). [R]
   `doc/modules/ROOT/pages/verifying.adoc:1435` ("*Attributes:* any attribute other than the cerastes ones and
   `maybe_unused` ... ") — text outside this diff, but check 3 of the briefing names item 13's limits.
   `[[omp::directive(threadprivate(tp))]];` and `[[gnu::constructor]];` at file scope: `cerastes verify` prints
   only the front end's `warning #169-D: expected a declaration` and ends `verified` (probes `o03_threadprivate.c`,
   `s04_attr_decl_other.c`); gcc-16 and clang-21 accept the first silently under `-fopenmp` (that they then make `tp` thread-private is
   OpenMP's rule [I]; I did not inspect the generated code). The same
   attribute on a statement or a block in a function is refused (`cerastes-unrecognized_attribute`, probes `o01`,
   `o02`), so the hole is the file-scope form only. This is the one finding where the page says "rejected" and the
   tool accepts. I classify it should-fix rather than blocking because the tool behaviour predates the record, is
   listed there with its home, and needs `-fopenmp` in the native build to matter; if the rule is that any
   documented rejection the tool does not perform is blocking, it is blocking. Fix on the page: say that an
   attribute-declaration at file scope is not checked yet (the new paragraph at `annotations.adoc:116` is the
   natural place, with finding 2).

2. **"Another spelling is dropped and the function is verified without it" is false for `cerastes verify`.** [R]
   `doc/modules/ROOT/pages/annotations.adoc:116-119`. Every spelling I tried is refused, in C23 and C++20:
   `__attribute__((requires(x > 0)))` before a function, after its declarator, on a prototype;
   `[[__cerastes__::requires(x > 0)]]`; `[[__cerastes__::__requires__(...)]]`; `__attribute__((ghost(...)))` and
   `__attribute__((__ghost__(...)))` as statements and on a variable; `[[__cerastes__::__ghost__(...)]];`;
   `[[__cerastes__::check(...)]];`; `__attribute__((check(...)));`. The tool says:
   `error #cerastes-unrecognized_attribute: the attribute "[[requires(x > 0)]]" is not recognized: it would be
   ignored, so what it was meant to say would not be checked (decision 0011 item 7)`; `[[cerastes::__requires__(...)]]`
   is the front end's `#1097: unknown attribute`. Only the walker (`--cerastes_walk`) lists such an attribute and
   goes on. The sentence comes from session 3's Audit E note 6 (`internal/notes/m4.5f3.md:60-68`) and no longer
   describes the tool; it also contradicts `verifying.adoc:1435`. Safe direction (the tool is stricter).

3. **The front end's errors are named by identifiers the tool never prints.** [R]
   `annotations.adoc:1669` (`spec_only_name_in_code`), `:1705` (`spec_only_dependent_statement`), `:1706`
   (`spec_only_in_template`), `:1707` (`spec_only_in_constexpr`), `:1743` (`spec_only_redeclares`). None of these
   strings is in `src/` or in any output. What a user sees:
   - `error #3628: variable "g" is spec-only: its name can only be used in spec-only code` (the quoted message text
     is exact; reproduced for a plain use, `sizeof`, `_Generic`, `decltype`, a template argument, and a ghost local
     that shadows a real variable or a typedef);
   - `error #3621: the spec-only code of attribute "cerastes::ghost" cannot be the body of a statement` (`if`,
     `else`, `while`, `for`, `do`, and the raw attribute under `#ifdef __CERASTES__`);
   - `error #3620: ... cannot be in a template`;
   - `error #3622: ... cannot be in a constexpr or consteval function or a lambda: constant evaluation would
     execute it`;
   - `error #3618: function "lem" was declared before: spec-only code cannot redeclare it`.
   Give the numbers (the page already cites `#550-D` that way).

4. **Wrong tags; each form is refused, by another diagnostic than the page names.** [R]
   - `annotations.adoc:1762-1763`: a lemma's call "in ... code ... is `cerastes-ghost`". In code it is the front
     end's `#3628: function "lem" is spec-only: its name can only be used in spec-only code` (a call and an address).
     In a `requires`, a `check` and a ghost initializer it is `cerastes-ghost`, as written.
   - `annotations.adoc:1566-1568`: `s[0]` is the front end's `#852: expression must be a pointer to a complete
     object type`; "a sequence of the wrong type" (`cerastes_seq_concat`, `==` or `?:` over `cerastes_seq(int)` and
     `cerastes_seq(long)`, or a sequence and a pointer) is the front end's `#42-D: operand types are incompatible`
     (`#42` in C++). `s + 1`, `!s`, `s < t`, `s ? :`, `(*s)(0)`, `(long)s`, `(void*)s`, a cast to a sequence type and
     `s == 0` are `cerastes-sequence`, as written.
   - `annotations.adoc:1796-1802` ("each `cerastes-ghost` ... or the front end's error"): a `volatile` parameter is
     `cerastes-annotation_side_effect` ("a read of a volatile object is not allowed in an annotation", twice), a
     reference parameter is `cerastes-unsupported_type`. The other forms of that list I ran (about 30) are `cerastes-ghost`
     or a front-end error (`#3625` for a leading `[[noreturn]]` or GNU attribute, `#3617` for an `auto` parameter).

5. **Standard input never reaches `cerastes-preprocessor_scan_incomplete` in `cerastes verify`; and the rule's open
   residue is on no page.**
   - `verifying.adoc:1201`. [R] `cerastes verify -` answers `option "-" is not supported`; a pipe or a FIFO as the
     file is the front end's `Catastrophic error #1697: cannot open source file "/dev/stdin": not a regular file`
     (exit 2); `/dev/stdin` redirected from a regular file is read twice and scanned like any file (a
     `__COUNTER__` in it is refused, a clean program verifies). Only the front-end run (`cerastes-fe ... -`) prints
     "the source files could not all be checked for __COUNTER__ and _Pragma: cannot read "-"". Fail closed in every
     case; the page names a tag the user cannot get that way.
   - `verifying.adoc:1182-1186` and `dev/soundness.adoc:119-122`. [I] The page says a program "that could form
     either by pasting tokens together" is rejected, and the soundness page cites item 18's erasure argument
     without its premise. Record 0074 item 18, "Still open": the token kinds that re-split are probed, not proved
     (header names and a left operand `__VA_OPT__(...)` not probed; a file changed on disk between the two reads).
     `dev/soundness.adoc` does not mention the preprocessor rule at all. No counterexample known or sought here; the
     developer page should state the residue.

## Notes

6. `annotations.adoc:1592-1594`, `error-messages.adoc` (conversion): "converted" is listed among the positions that
   get the `size_t` check, but a cast to `size_t` itself does not: `(size_t)cerastes_seq_len(s) <= SIZE_MAX` raises
   no `conversion` error and is not provable (probe `p01c`), as record item 6 says (the cast is elided). The length
   stays exact, so nothing wrong is verified. [R]
7. `annotations.adoc:1519`: `cerastes_seq(const int)` is read as `cerastes_seq(int)` [R], and each use draws the
   front end's `warning #815-D: type qualifier on return type is meaningless`, which no page mentions.
8. `annotations.adoc:1740`: "defined in the file that `cerastes verify` verifies": a lemma in a user header is
   accepted and verified too (probe `h02`). The page is narrower than the tool. [R]
9. `annotations.adoc:2248`: `--cerastes_walk` refuses a file whose only ghost code is a lemma as well, with the
   same text ("ghost code is read only by `cerastes verify` ... this run does not verify"). [R]
10. `annotations.adoc:1239-1240`: the reservation of `cerastes_` and `CERASTES_` names is stated, not enforced, for
    a function (`int cerastes_my_counter(int)` verifies with no diagnostic) and for `#define cerastes_my_own`;
    `#define CERASTES_MY_THING` and every header name I tried, the internal `cerastes_seq_*_` ones and
    `CERASTES_LEMMA_ANCHOR_` included, before or after the include, are `cerastes-annotation_macro_changed`. [R]
11. `tutorial/sequences.adoc:161-172`: the text says the lemma's fact holds "for every length" and that the
    invariant follows from the lemma's call; the listing's lemma requires both lengths at most 1000, and the loop
    also needs the written step `CERASTES_CHECK(seq_sum(cerastes_seq_of(int, a[i])) == a[i]);`. Both are visible in
    the listing and unexplained in the prose. [R by reading]
12. Audit setup. The frozen `cerastes` reads `<cerastes.h>` from the session worktree
    (`.../worktrees/m4.5f3/include/cerastes.h`, the path in its diagnostics), not from the audit worktree; the two
    files are byte-identical (`cmp`), so the results stand. `scripts/cerastes-fe.sh` run from the audit worktree
    fails on every file ("the macro "CERASTES_H" cannot be defined here") because it passes the audit include
    directory; I ran the walker by calling the binary with the session's include directory.

## Reproduced (check by check)

**Check 4, console blocks.** `sequences_pop_wrong_ensures_error.c:61` with the note at `:52`;
`sequences_pop_empty_error.c:119` with the note at `:84`; `sequences_stack.c: verified (9 functions; ...)`;
`sequences_sum_no_step_error.c:21`; `sequences_sum_prefix_no_lemma_error.c:40`: all exact.

**Check 1, accepted, verified or harmless.**
- A ghost statement and a lemma are nothing natively: 11 of the must-verify examples compile with gcc-16 and clang-21,
  C23 and C++20, `-Wall -Wextra -pedantic`, with no warning.
- The anchor and its prefix: of 20 prefixes before `CERASTES_LEMMA(...)`, all are native errors in all four
  compilers except `__extension__` (accepted, no effect) and `extern "C"` (C++ only, no effect; cerastes verifies
  it). `__attribute__((constructor))`, `alignas`, `[[deprecated]]` are errors with GCC and clang, as
  `ordinary-compilers.adoc` says. The emitted Viper has no row for the static assertion.
- A macro wrapping `CERASTES_LEMMA` is read as a lemma (verified; its wrong-`ensures` twin fails in the lemma).
- The raw attribute for a ghost statement: `ghost_spelled_out.c` verifies; the raw form at file scope and
  `CERASTES_GHOST(...)` at file scope are `cerastes-ghost`.
- The length is exact: `cerastes_seq_len(s) <= SIZE_MAX` is not provable in a lemma's `ensures` or a pure
  function's body; `>= 0` is.
- The element range needs not be written: `r <= 127 && r >= -128` verifies for `cerastes_seq_at` of a
  `cerastes_seq(signed char)` parameter and `r <= 126` fails; a ghost sequence assigned in a loop keeps its range
  with no invariant (the emitted loop carries `invariant sq_in(...)`, checked, not assumed).
- "No program reaches" the sequence-range precondition: an out-of-range `cerastes_seq_of` element passed to a pure
  function, to a lemma or stored in a ghost local gives the `conversion` error only. The result-range message
  appears beside that `conversion` error, as written.
- A lemma's fact holds because its body proved it: a false `ensures` is a `postcondition` error in the lemma; a
  lemma that calls itself on the same argument is `termination`; one without a measure is
  `cerastes-missing_decreases`; one that keeps an instance is `leak`; a failed `requires` at the call is
  `precondition` at the ghost statement's line with the note at the clause.
- A ghost statement writes its ghost local only: `++g`, `g += 1`, `x = 1`, `*p = 1`, `g = (x = 5)`, `g = x++` are
  `cerastes-ghost`; an initializer or a lemma argument with `x++`, `x = 5`, `x += 1`, `(*p)++` is
  `cerastes-annotation_side_effect`; a call of an ordinary function is `cerastes-call_in_annotation`. A ghost
  assignment in a loop is havocked (`check(g == 0)` after the loop fails).
- `dev/soundness.adoc`: the kept Viper of `sequences_sum_prefix.c` has exactly the eight prelude functions named,
  all total, no `inhale`, `assume` or `decreases _`, the lemma as a method with its body, and its call as a method
  call preceded by `assert sq_in(...)` rows.

**Check 2, refused or reported.** Besides findings 2 to 5: `cerastes-sequence` for `bool`, enumeration, structure
and pointer element types, for a non-integer index, count or element, for a sequence as a parameter, result or
local of an ordinary function, a member and a global; `cerastes-spec_call_in_code` for an operation in code;
`out-of-bounds`, `conversion` and their four quoted texts, the `tbl()` spelling and the `unsigned long` name;
the lemma-contract row at the `CERASTES_LEMMA(` line; `permission` for a getter in a `check` or a ghost statement
without the instance; exit status 3 for the getter with no `cerastes_seq_empty` (Silicon's "Could not resolve
expression sq_empty()"); `cerastes-ghost` for every ghost-local type and form listed (a `static` ghost local is the front end's `#3627`,
two declarators `#3617`), a ghost variable at file
scope, a statement expression, `if constexpr`, a `static` initializer, a lemma in a namespace or an `extern "C"`
block; `cerastes-annotation_macro_changed` for `ghost`, `decreases`, `live`, `owns_block`, `cerastes_unfolding`,
`cerastes_old_value`, `cerastes_seq` and its seven operations; `cerastes-preprocessor_state_change` for
`__COUNTER__` (code, annotation, macro definition), `_Pragma`, `a ## p ## b`, `x ## __VA_ARGS__`, an unclosed
quote in `#if 0`, with `pre ## p ## post`, the GNU comma paste and a comment accepted; the three message texts I
looked up in `src/` (sequence passed, sequence returned, the measure's instance) are as quoted.

**Check 3, limits.** Item 8 (exit status 3), item 13 (a prefix that verifies and does not build), item 16's
listed limits (`#550-D`, repeated errors, the lemma-contract line) are on the pages. Missing: findings 1 and 5.
A `goto` or a `case` that jumps past a ghost local is `cerastes-unsupported_statement`, and a ghost statement
after a label verifies correctly; neither is on a page, and neither needs to be.

## Not determined

- An include chain deeper than 256 files: the constant is in `src/backend/annotation_checks.cpp:1479`; not run.
- The "Not yet" forms of sequences one by one (the direct `cerastes_unfolding` with a sequence, a sequence getter
  over owning-member nodes, the predicate-body forms beyond the example): not run.
- A loop that calls a lemma holding an instance being a loop over instances; a lemma over owning-member nodes; the
  markers (`CERASTES_OWNING`) on a lemma's parameter: not run.
- "An unevaluated operand, a `case` label, an array bound" for a ghost statement: only the message text lists
  them; I ran the statement-expression, `static` and `if constexpr` forms.
- Whether a native compiler warns on `cerastes_seq(const int)`; the `unsigned long` name on macOS.
- Item 18's open residue itself: no route was searched for; that was Audits G2 to G7's subject.

## Files

- Probes and outputs (510 files): `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s5/audit-d/probes/`
- Example runs: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s5/audit-d/` (`tut-*.out`, `ref-*.out`, `cxx/`)
- Kept Viper: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s5/audit-d/sum_prefix.vpr`
- Runner: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s5/audit-d/run.sh`

No process of mine is left running. Nothing was written in either worktree outside `build/m4.5f3/s5/audit-d/` and
this report; the one scratch file I used outside them (the prefix probe, in the session scratchpad under `/tmp`)
is deleted.
