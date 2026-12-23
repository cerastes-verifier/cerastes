# Audit 745, scoped re-read: `b3a94106bc`, `736c7b1d3d`, `0496dd9dfb` (the flag takes effect in C only)

Run 2026-12-23 15:05Z to 15:15Z. [R] = ran or read in this run; [I] = inferred.
A = /tmp/claude-1000/s/398352668150/scratchpad/audit-745, S = .../worktrees/m5b/build/m5b/s1b, F = .../worktrees/m5b-fork-745 (clean, 0496dd9dfb).
Three builds: **HEAD** = A/bin2 (copy of S/745/stock/bin, cpfe sha256 7a841000..., linked 15:03:12Z; the commits after it are
tests and one `.rst` file only [R: `git diff b3a94106bc..m5b-745 --stat -- src doc`]); **b75a** = A/bin (my copy from the first
round); **parent** = S/745/parent-stock/bin (the lane's build of `7ca74c058a` from `git archive`; I did not rebuild it).

## Verdict

**No blocking item.** The three questions: yes, yes, yes, with the notes below. One correction to my first report (item C3).

## 1. Does C++ behave as `7ca74c058a` in every form? Yes, in every form I tried.

- Reading [R]: `is_accepted_incomplete_place` starts with `C_mode()` (`F/src/exprutil.c:11713`), so in C++
  `incomplete_place` is always FALSE and `arg_default_promote_operand` takes the parent's branches (`:11744-11791`);
  `incomplete_place_type` is set only in the C branch (`:11751-11753`), so the added test in `conv_glvalue_to_prvalue`
  (`:23350`) is always true; the folding skip is gone; the end-of-unit list is never appended to in C++. What still differs
  from the parent in C++: the registration accepts the flag, five test attributes, two more saved variables in a
  precompiled header.
- Run [R]: 52 C++ probe files (my first round's, plus y1 to y7 for the removed paths: dependent and non-dependent operands
  in function and class templates, `V<int>` before and after its definition, `C<int>` and its member class, a local class of
  a function template, a generic lambda, a concept) in two modes (clang with instances, default): HEAD on the file as
  written against the parent on the same file with `r_place`/`r_tplace`/`r_place_post` renamed to `r_pre`/`r_tpre`/`r_post`
  (same signatures): **102 of 104 runs give the same diagnostics** (position, severity, text). The two others (y6.cpp)
  differ only by `r_pre` not applying to a statement; the errors at the operands are the same (A/cmp_cpp.py).
- Per unit and precompiled header [R]: two C++ units, the flagged operand in the second, completed later or never: error at
  the operand on HEAD, as on the parent with `r_pre`; a header with a flagged place under `--create_pch`: error at the operand.
- Other tests [R]: 139 `GH-*` files that use the test attributes, 1091 cases: whole output identical on HEAD and parent
  (A/regfull-cpfe.txt); the 97 C++ files, 861 cases, with `cpfe-cp` too (A/regfull-cp.txt).
- **Note N1 (as the lane says):** `--c++20 --microsoft_bugs`, a never-completed class directly in a flagged attribute, is
  accepted again (rc 0 on HEAD, rc 0 on the parent with `r_pre`; b75a refused it). That is "as `7ca74c058a`". In C the flagged
  indirection is still refused in that mode [R], but a non-indirection (a variable) and every unflagged attribute take the
  Microsoft branch as before [I for the variable; R for `r_pre`, first round]. My first report's item 5 stands and is now the
  only known way to an accepted never-completed operand: cerastes does not refuse the mode [R, read, first round]; whether
  a cerastes run can be in it is **not determined** (no cerastes wrapper in S/bin-new to try it with).

## 2. Is C unchanged, and is the end-of-unit check still reached? Yes.

- 40 C probe files (all of the first round, plus f1, f1b, f2 for places whose address is a constant and f3) in three modes
  (clang, default, gnu): **120 of 120 outputs identical on HEAD and b75a** [R].
- The removed folding skip [R]: `owns(*&v)`, `owns(*&cv)` with `cv` later given a constant initializer, `owns(*gp)` with a
  `static ... *const`, `*(struct w *)0`, the address of a compound literal, a string literal cast, a structure that turns
  out to be empty, a union: the redeclaration after the completion matches (A/p/f1b.c, f2.c: rc 0). Raw `--il_display`
  argument trees before and after are identical for a function and typedef pair and for a six-operand pair with constant
  addresses, a null pointer cast and an `_Atomic` operand (A/il2).
- Several units [R]: never completed in the second unit, in the second and third, with the other unit completing a type
  of that name (both orders): error at each operand; completed in its own unit: rc 0.
- Precompiled header [R], **this time loaded** (`setarch -R`; the output says "using precompiled header file"): the header's
  operand is refused when the using unit does not complete the type and accepted when it does; also for a header file
  created by a unit that never completes it; same on b75a.
- An error elsewhere [R]: an undeclared name before and a syntax error after, two never-completed operands: all reported
  (A/p/f3.c); a precompiled header plus an error in the using unit: both reported (A/w/m4.c).

## 3. Do the 102 cases show what they claim? Yes.

- HEAD [R]: `-c-ok` 3 of 3, `-c` 47 of 47, C++ 52 of 52 (`cpfe`); C++ 52 of 52 with `cpfe-cp`.
- b75a [R]: C++ 0 of 52 (50 accepted there with rc 0; the two list cases fail on the unknown attribute); `-c-ok` 0 of 3;
  `-c` 37 pass, 10 fail (cases 18 to 22 and 42 to 46: the list and first-declaration attributes). As reported.
- Parent [R]: 98 of 102 fail; the four that pass are the unflagged attribute and "outside an attribute", twice.
- **My item 2 is fixed** [R]: cases 5 to 13 and 24 (clang) and 29 to 37 (default) complete `struct w`, and with `struct w`
  complete from the first line each compiles with rc 0, so the incomplete place is their only error and a place accepted by
  mistake would make the case fail. No mutant build was made (the lane says so too).
- Messages checked against the recordings [R]: case 22 is the first-declaration rule ("did not appear on original
  declaration"), 23 the nested block, 24 the by-value `overloadable` function.
- My items 3 and 4: `(X+)` on a routine and a loop, the flag with `RAF_FIRST_DECLARATION`, and the tag completed in the
  body are now cases, accepted and refused [R].

## Notes (none blocking)

- **N2.** `GH-incomplete-place-c-ok.sft.c`: the empty-structure block is under `#ifdef __GNUC__`, which is defined in the
  gnu case only, not under `--c23 --clang_version=210108` [R: `--preprocess`]. So that form is shown in the one mode
  cerastes refuses. The behaviour in the clang mode is right (A/p/f2.c, rc 0). Guard it with `__clang__` as well.
- **N3.** The C++ file has no template or class template instance case any more (the old cases 4 to 7); only my probes
  cover them.
- **N4.** Still no test file for several units or a precompiled header (it needs EDG's harness, the lane says).
- **N5.** Unchanged from the first round: `owns(*&v)` is accepted in C where `owns(v)` is refused; the C-style cast and
  `&` cases remain accepted in C++ through a `const T &` parameter, as on the parent (`ext_intf.rst` now says so).

## Corrections to my first report

- **C3.** Its precompiled-header line was weaker than written: those runs printed "memory usage conflict with precompiled
  header file", so the header was read again as text and the saved list was not exercised. The runs above do load it.
- Its item 8 (unrecorded parent binary) no longer applies: this round uses the lane's `git archive` build.

## Not looked at

EDG's docker harness; the recordings beyond three samples; modules; a cerastes build or run; `S/745/upstream-section.md`;
`S/745/ilcmp-c.py` (read its output only); a build with cerastes's macro set.
