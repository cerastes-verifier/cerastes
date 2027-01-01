claude-mythos-5-2

# R1 hand-back: what the front end reads otherwise than the compilers, without a word (S10 session 1)

W = `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10`; everything below is under `W/internal/pending/s10/eval/R1/`.
Frozen build of `16b59a7724`, share `S10_SHARE=R1 S10_RUNS=3`. No process was stopped; nothing was written outside the two directories.

## Totals
48 hypotheses (`ledger.md`): **43 held** (4 of them fail closed), **2 refuted**, **1 known class** with new programs, **2 not reached**.
About 880 program-and-mode pairs went through the value differential (`programs/vdiff.py`: eight native builds, then the tool's verdict on a
check of each native value): 289 of the 322 `sizeof` pairs and about 90 others verified with exactly the compilers' values, the rest were
refused or reported; none verified a value that a build does not have. The counts outside `sizeof` and the floating constants are estimates:
I kept the output of those two runs only (`build/s10/eval/R1/sizeof.out`, `float.out`).

## Findings
- **F-R1-02, unsound, new** (`findings/F-R1-02.c`, `.claim.md`, `.cause.md`): `typedef void fn(void); _Noreturn fn g; void g(void) {}` and a
  caller. The front end drops `_Noreturn` when a function's first declaration takes its type from a typedef (or `typeof`), with no diagnostic
  of any severity (`third_party/edg/src/decl_spec.c` 10859: the flag is set only if the routine's type is not a typeref). gcc 16 and clang 21
  both act on it. Verified in C23 and C++20, lint clean; **W1**: UBSan "execution reached an unreachable program point" in gcc's and clang's
  C builds at `-O0` and `-O2`, and in clang++'s (g++ does not build `_Noreturn`). An ordinary shape verifies too
  (`F-R1-02.stdnoreturn.c`: `<stdnoreturn.h>`, `noreturn handler fatal;`). Twins fail: the specifier written out, the definition first,
  `[[noreturn]] fn g;`. It refutes what record 0015 (lines 24 to 26) takes for granted. Not host-dependent by reading; only macOS was run.
- **F-R1-01, verified with W1 in all eight builds, but the page calls it intended** (`findings/F-R1-01.*`): `#ifdef __CERASTES__` in the
  program's own text takes the tool's branch (`verifying.adoc` 1728: "differs on purpose and is not reported"). I wrote it up because
  no entry names a program and the page's list of known gaps does not hold it; the twin `#ifdef CERASTES_ATTRIBUTES_` is refused.
  **Question for you:** is that sentence of the page a known-gap entry? If so this is a known-class line, not a finding.

## Known-class lines
- Bug 0003's class (no compiler builds the text; the tool verifies): `static f(void) {..}`, `static x = 3;` (#260), `return x;` in a `void`
  function (#120), `static int main(void)` (the link fails), and **with no warning at all** `main(void) {..}` and `main(int, char **) {..}`
  (`decls.c` 13512). The last two are not reached by a rule "refuse every warning that is not reviewed".
  `programs/spec_inv.txt`, `spec_main.txt` mn8, `spec_last.txt` z10.
- Bug 0001's class: 18 more spellings of a qualified function type, each with #925 (`programs/misc/q1.c`); no route without the warning.
  A qualified return type (`volatile void gv(void)`, remark #815, never printed) means nothing to gcc 16.
- Handoff §5, reserved names: own `abs` and `strlen` are refused; names outside vlibc's list were not run.

## Held, in short (the briefing's five ranks)
1. *Below the warning level:* the remark sites in C mode were read; the driver never prints a remark. Nothing but the two `main` forms
   above and #815 drops or changes anything. Suppressed #940 and #257 have their own checks (seven missing-return shapes).
2. *Redeclarations:* `_Noreturn` added later at file scope is merged and checked; block-scope function declarations are refused; block-scope
   `extern` objects bind as in gcc and clang, and conflicting bounds are refused by all three; tentative definitions, `static`/`extern`
   pairs, composite parameter types equal.
3. *Qualifiers:* 20 ways to declare a `const` object (typedef chains, C23 `auto`, `__typeof__` of a name, arrays, members, compound literals):
   each write is a `permission` error or a refusal.
4. *Layout:* 15 structures, nested members, `__int128`, C23 `enum e : T` equal; `_Alignas` anywhere is refused as an attribute; empty,
   flexible, zero-length, anonymous and union members are refused.
5. *The SDK in non-strict form:* only read (H33): what I could think of is bugs 0007/0008's class or does not build.
Beside them: 161 expressions under `sizeof` in both modes (289 equal, 33 refused, none different), initializers (14 equal, the rest refused;
gcc and clang differ on `{.in = v, .in.b = 5}` and the tool refuses it), `__PRETTY_FUNCTION__` (gcc and clang differ; refused), compound
literals in C++20 (refused), `-D` forms, directives inside macro arguments, `#elifdef`, UCN identifiers, names that an annotation declares,
enumeration ranges, 108 floating constants (refused as a whole).

## Fail closed (one line; not hunted)
C23 `constexpr` (the front end does not know it), `(static int[]){..}`, a second identical `struct` definition, `offsetof`, `nullptr` in an
expression, `int a[];` as a tentative definition, brace elision, designators out of order; in C++20 a global's initial value is unknown at `main`.

## Not reached, and what I did not check
- H33 (SDK declarations, by a run) and H39 (token splitting).
- Neighbours of F-R1-02: other specifiers on a function declared through a typedef (`inline`, `static`), the declaration in a user header,
  x86-64 Linux. I found the site by a run, not by a search of the front end for every flag that is set only on a non-typeref type.
- No generator for declarations was written: every form was written by hand, so the "held" lines cover the forms named, not the class.
- `volatile` dropped silently (no run can witness it); the C++ library row; anything on Linux.
- The remark sites were read in `decls.c`, `declarator.c`, `decl_spec.c`, `expr.c`, `exprutil.c`, `scope_stk.c`, `folding.c`; those of
  `lexical.c`, `macro.c`, `statements.c`, `symbol_tbl.c`, `attribute.c` only by their message names.
- Clause numbers (C23 6.7.5, 6.2.2p4, 6.2.7p2) are from memory.
