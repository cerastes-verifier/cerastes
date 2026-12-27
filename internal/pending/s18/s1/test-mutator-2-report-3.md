# test-mutator-2 report 3 (S18 session 1: Commit 2 on H2; Audit H's B1), 2026-12-27

All paths are under `W/build/s18/s1/` (W = `.claude/worktrees/s18`). Binaries: copies of `frozen/h2` (sha256 of
`cerastes`, first 16: 380318a53304c250) and `frozen/h1` in `test-mutator-2/bin/`. Runs one at a time. Counsel calls: none.

## Part A: Commit 2 on H2
**No difference in tag, line or number; one new draft of mine needed a correction.** [R] (`out/h2/*.json`)
- 21 rejected runs' files (the H2 drafts, both modes, and `contract_incomplete_in_header_defined_here.c`), no-prover
  hook: exactly the one error at the definition. 36 runs.
- 10 verified drafts and the two 1730 drafts, with Silicon: verified; `precondition` at L22. 19 runs.
- The page's two examples (layout with test headers): `structure_in_c_file_rejected.c` refused at `struct widget {`,
  `structure_in_private_header.c` verified.
- The `b` halves: 23 runs, each refused with one error (H2 reads them as it reads `a`).
- Correction (question 160): `own_text_structure_reads.c` printed `#550-D` ("variable `got` was set but never used"),
  which the harness would fail. `[[maybe_unused]]` added; [R] one error at L8 and nothing else on H2, verified with no
  stderr on the base. My earlier base runs read the exit status only; the other drafts' outputs hold no warning.

Your points:
1. `member_own_contract` is a must-verify draft (verified on base and H2, both modes, native clean); `global` names it.
2. **Owning globals** (`global`, `global_member`, rejected, c23 and c++20). `global` (`extern struct widget *g
   CERASTES_OWNING;`): `a` and `b` verify on the base; they link only as common symbols (`gcc -fcommon`: both files
   define `g`, since a unit verifies only a global it defines), then ASan `heap-buffer-overflow`, exit 1.
   `global_member` (the form of `edg-backend-2/probe/g`): `a` verifies; no `b` does (the caller needs the tie
   `g->in == old(g->in)`, and the base refuses that comparison in a contract of a function without a body), so no pair.
3. `owns_all` (rejected; `// Pins:` names item 30), its way out `owned_macro` (the twin).

**H2 drafts now:** 19 rejected, 10 verified, 29 headers (`headers_check.py`: 29 tests, 0 problems, 0 orphans), in
`test-mutator-2/drafts/tests/memory/`; generator `gen2.py`.

### The H2 text, read as a user (findings; lines and tags are right)
The text: "`widget`, which this file completes, while the contract of `widget_set` ("...block.h", line 8) uses more of it
than a pointer to it: a header's contract means the same in every file only if no file that includes it completes what
the contract uses (define it in a header; one that only this file includes is enough; record 0076 item 27) is not
supported by "cerastes verify" (decision 0037)".
1. **It reads broken.** The tail "... is not supported by "cerastes verify" (decision 0037)" lands after the advice, so
   the last clause reads "define it in a header ... is not supported". 0037 is not this rule's record, and a user needs
   neither record number.
2. It opens with a name and a relative clause, not with what is wrong.
3. **`owns_all`: it does not fit.** It names "the contract of `widget_set` ("...own_text_structure_owns_all.c", line
   12)", the user's own file, then speaks of "a header's contract". It names neither the header's macro nor the limit's
   way out (`cerastes_owns_block(p)`, or the contract written out).
4. **For an array the advice is a poor one.** The way out is the bound in the header's declaration (`extern int
   t[2];`): [R] `test-mutator-2/probes/arr/` verifies on H2.

## Part B: Audit H, finding B1 (Commit 1), drafts in `test-mutator/drafts/tests/annotations/` (`gen.py`)
| draft | mode | base | H1 | expects after the fix |
|---|---|---|---|---|
| `negative/own_text_literal_hides_comment.c` (`0'$ /* '` on a `#define`) | c23, c++20 | verified | **verified** | one error at `OWN_TEXT_DROP(` |
| `negative/own_text_raw_string_hides_comment.cpp` (`R"(" /* )"`) | c++20 | verified | **verified** | the same |
| `negative/own_text_skipped_literal_hides_comment.c` (the literal on a `#elif` line under `#if 1`) | c23, c++20 | verified | **verified** | the same |
| `own_text_literal_in_define.c` (the literal, then the include; `// */` at the end) | c23, c++20 | verified | **exit 3** | verified |
| `own_text_raw_string_in_define.cpp` | c++20 | verified | **exit 3** | verified |

- [R] Each rejected draft needs a second include after `) // */`: without one, the false range covers the last include
  and H1 stops with exit 3, as `raw/r2.cpp` does.
- [R] `raw/r2.cpp` and `r3.cpp` as written are not valid programs after the fix: they hold `#define N 3` above a header
  that names `N`. My two positives hold no such `#define`.
- [R] A raw string on the `#elif` line is refused already (`ambiguous_source_text`, "a string literal in a condition"),
  so the `#elif` draft holds the character literal.
- Each rejected draft has a `b` half that verifies (`test-mutator/pairs/negative/`). **No pair links natively:** gcc and
  clang do not compile an `#include` inside a macro call's arguments, so this wrong verification is of cerastes's
  reading alone, as `invocation_around_include` is.
- [R] The two positives are native clean; `headers_check.py`: 76 tests, 0 problems, 0 orphan headers.


## Part C: `frozen/h1b` (the fix; sha256 first 16 cab1ba032e700a8a)
**No difference.** [R] (`out/h1b/*.json`, one run at a time)
- All H1 rejected drafts, the three B1 ones among them, no-prover hook: 92 runs, each exactly its tags, lines, count and
  warning. The three B1 drafts are refused at `OWN_TEXT_DROP(`.
- The H1 positives and the `error` twin, no-prover hook: 34 runs, all accepted. The two B1 positives with Silicon:
  verified, 3 runs (no more exit 3).
- The `b` halves: 78 runs, none changed against H1; the five new ones are accepted.
- The H2 drafts (H2 is not in h1b): 52 runs, all accepted. Page examples: only `includes_first_rejected.c` refused (L6, L7).

The four texts of report 2 are changed and now say what to do [R: read on the drafts]: a feature-test macro ("define it in
a header that every file includes first"), an unfinished header (the file, the line, what is open), the two builtins
("take it out of the header"; `__INCLUDE_LEVEL__` "counts how deep the `#include`s are"), a self include ("put what both
need into a header").

**Not run:** `run_tests.py` on any draft (none is in `tests/`), Silicon for the H1 positives on h1b (no proofs there yet),
`run_contracts.py`, `check_doc_examples.py --html`.
