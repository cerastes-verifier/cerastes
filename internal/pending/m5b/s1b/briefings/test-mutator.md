# test-mutator: the tests of question 1010, and a table of what the pin's one fix changes

Worktree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b` (branch `m5b`); session directory `S=build/m5b/s1b`. You own `tests/` here and nothing else; commit nothing, stage nothing.
Never `cd` into another worktree (`git -C`, absolute paths). Never call the advisor. Machine: M4.7's session runs Silicon beside us; **at most 4 verifier runs at once**, one `run_tests.py` at a time.
Never edit an `expect:` line of an existing test.

**Read:** `internal/decisions/0007-edg-attribute-registration.md`, "Amendment (2026-12-23, M5b)" (the rule and the defect); `internal/pending/m5b/s1/probes/lead-hole2/` (`h1.c`, `h1.cpp`, `h1_twin.c`); `tests/README.md` (grammar);
`tests/annotations/negative/requires_prefix.cpp` and `c_prefix_contract_on_libc_redeclaration.c` (style: `twin:`, `Mutation of the twin:`, `Pins:`); `src/backend/register_attributes.cpp` (the attributes and their flags).
Wait until `$S/bootstrap.log` ends with `exit 0` (a build with the new pin, `76cfd06573`); the build **without** the fix is S16's, `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16/build/` (`cerastes`, `cerastes-fe`; read only; its `env.sh`).

**1. New tests** in `tests/annotations/negative/` (must fail) and `tests/annotations/` or `tests/memory/` (must verify), C23 and C++20 (both spellings):
- `prefix_contract_later_declarator.c` / `.cpp`: `h1.c` / `h1.cpp` made into tests: the two errors `cerastes-contract_not_after_parameters` at the declaration's line. State in the header that both verified before the fix.
- the twin that verifies: a declaration of two functions, each with its own contract behind its parameters (`void aa(void) CERASTES_REQUIRES(…), bb(void) CERASTES_REQUIRES(…) CERASTES_ENSURES(…);`, `aa` declared before), and a caller that meets both; and its must-fail twin, where the caller breaks `bb`'s requires (`precondition` at the call).
- one more must-fail form each, if it behaves differently: three declarators; the second function declared before, not the first; `decreases` in front.
Look first for tests that hold these already (then name them instead). Run each new test through Silicon in its modes, on the new build; run the must-fail ones on S16's build too, and say what they gave there.
**2. A table, `$S/leading-table.md`:** every attribute that cerastes registers, written in front of a declaration of two functions (`X int f(int), g(int);`), with `f` declared before with it, declared before without it, and not declared before; C23 and C++20; the result of `cerastes-fe` (accepted, or the diagnostic) and, where
both builds accept, whether `cerastes_walk` lists the same attributes on `g`: on S16's build and on the new one. **Every difference is a line of your report** with the program. (The front end only: no Silicon.)
**Report:** `$S/test-mutator-report-1.md` (the outcome first; each new file, its modes and results; the table's differences; what you did not run), and a short hand-back.
