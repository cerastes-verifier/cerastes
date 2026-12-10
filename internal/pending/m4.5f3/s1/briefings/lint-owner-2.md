# lint-owner (a fresh instance), M4.5f3 session 1: item 19's sequence rules for Part A

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent); `build/m4.5f3/s1/briefings/lint-owner-1.md`
(your role, files and share: 1 verifier run); your predecessor's `build/m4.5f3/s1/lint-owner-report-1.md` (the cases
item 19 changes, the blockers, Q1 to Q7, the planned rules SQ1 to SQ6 with their batteries) and
`build/m4.5f3/s1/lint-owner-state.md` (take it over); **record 0074**
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`): items 4, 5, 11 (the prelude's fixed text is printed
there, and is byte for byte `build/m4.5f3/s1/s60/prelude.vpr`), 19 and 21; the second il-analyst's lint notes in
`build/m4.5f3/s1/il-analyst-s60-report-1.md` ("Lint findings"); the fixtures `tests/viper-smoke/memory/s60_*.vpr`
(hand-written Viper in the emitted style, not lint-clean: an example of the shapes, not an oracle).

**Answers to Q1 to Q7** (record 0074 item 19 now says Q1 to Q4): Q1 the prelude is in `src/viper/prelude.cpp`'s
`fn()` layout, one clause or body per line (the text above). Q2 yes: once the block equals its fixed text it is exempt
from every other rule (its `forall` in `sq_in` included). Q3 yes, the same exemption covers `lint_prelude_decreases`.
Q4 yes: the eight `sq_` names are declared only by the block. Q5 the implied facts (item 4): the implied `requires`
of a sequence parameter is a row of each application (category `precondition`), the implied `ensures` is the
function's line `ensures sq_in(result, lo, hi)`, and in `f__wf` the fact (i) of a sequence-valued application is
`sq_in(<hva_ ghost>, lo, hi)` beside the integer form; **the exact emitted shape is the il-analyst's (A3)**, who will
report it: write the rule against the record and confirm it against A3's output before Commit 1. Q7 yes: the fixed text
as a constant in `lint_viper.py`, and a test that compares it with what the emitter prints in a regenerated program.

**Part A's scope (SQ1 to SQ6 as you planned, nothing of Part B):** the token entries (`Seq`, `|`, `++`, `..`;
`Set` and `Multiset` among the never-allowed); `Seq[Int]` in exactly the declaration shapes Part A's Viper has (a
`pf_` function's formal and result, a method formal where a sequence parameter reaches one, an `hva_` ghost's
formal and result, a ghost domain line) and nowhere else; the prelude block (exact text, once, contiguous; no `sq_`
declaration outside it); a bare `|`, `++`, `..`, `Seq` anywhere else refused; `sq_*` a prelude family; `pf_`
signatures, `lint_wf_formals` and the ghost-domain regexes reading `Seq[Int]`; the type-range fact for a `Seq[Int]`
callee exactly `sq_in(app, lo, hi)` with the callee's element bounds. A ghost local (`var x: Seq[Int] := …`) is Part
G's: not in Part A's admitted shapes. Getters' sequence shapes, entry values, item 10's rows and the `(G ? pg : d)`
default are Part B's (session 2): leave them refused and list them. Every rule is positive identification (default
deny) with its mutation battery; `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`,
`scripts/test_viper_tokens.py` pass. The token corpus test (`test_the_corpus_of_the_table`) needs a regeneration
that holds the new tokens: it runs before Commit 1 on A3's output (I will tell you the directory). **Audit AL** (the
auditor) then attacks your rules with hand-written Viper. Report as `lint-owner-report-2.md`.
