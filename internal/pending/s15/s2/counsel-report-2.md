**Proceed after the changes. "Commit 4 with the lint as it is" (state log 23:16Z) cannot stand: the lint suite is red.** Q1 to Q5 answered, none sent back. No soundness finding against `src`. `W`, `S` as in the brief.

## Before the commit
1. **Blocking: the new lint refuses a base fixture with no `const` object.** `S/orch/test_lint_viper-gl3.log` already shows two `F`. By load order they are `LintStepTaskCTests.test_audit_a1_finding_10b_..` and `.test_the_real_fixtures_are_clean`; both read `lint_step/real_five_global_shapes_g2` (real output, untagged).
   I linted that file in memory: Commit 3's lint gives 0 reports; the staged lint gives, at line 60, "the rows of `GB_gm__0` in `program_start` are read under a structure type's table, and no type witness entry names `GB_gm__0`".
   Cause [inferred]: S4 now reads `program_start`'s first `ensures` in every file, but `lint_witness_needs` drops the facts row from the groups only `if tagged`. The first receiver there is a matrix, which can have no entry. Fix to try: the same filter, with `lint_facts_row_witness`, for untagged files. The 0 reports on the base's 22,755 files did not show it: that corpus evidently has no such file.
   **Settled (no soundness content):** put this fix and lint-owner-d's B1 and S1 into Commit 4, then run both suites once and a short re-read of that diff. S1 is a widening since gl2: an always-true `__wf` row passes and a division by zero verifies, given a lowering fault. S2 is older and may stay listed. Splitting the lint off costs a second pair of suites, and Commit 4 would be red; Commit 3's lint is no way out, since it refuses every `const` structure.
2. **Blocking: a false page sentence** (`memory.adoc`, "What is said above of `&limit` holds for `&cfg` and for .. `&cfg.scale` and `cfg.step`"). That includes "compared with `NULL`", but in C `&g.x != NULL` and `g.a == NULL` are refused where the front end folds them (`notes/m8.md`, new section; `encoding.md` "Not built"). Say: only `&cfg` may be compared directly; put a member's address in a pointer variable first.
3. **Blocking: the message** (Q5).

## Questions
**1. Missing or unsupported.** Besides finding 1:
   - The last whole lint of the corpus (`orch/lintall/all.txt`) ended `rc=1`: 8 reports on the old `lend_loaded` pair, 20 MANIFEST notices (19 vlibc files not there, `st` without a MANIFEST). Lint the final lint over c4's own Viper and `orch/vl`.
   - **To be seen:** both suites on the final four files, each ending `Ran <n> tests`, `OK`, `rc=0` (`test_lint_viper` n >= 3,207; `test_lint_mutate` n >= 186). The runs now live are on files that will change: stop them. The GL3 re-read is done (`auditor-report-6.md`): B1 fail closed, S1, S2.
   - Should fix: no test compares `&g` or `&g.x` with NULL in place (only the probe `edg-backend-b/probes/acc/acc.c`). Pin one accepted and one rejected.
   - In order: `W` equals c4; the only `expect:` lines that go are the four approved flips; no golden; `src` gains no `inhale` or `assume`; static stages green.
**2. The records clarify; none changes the approved rule.** Should fix:
   - 0078 item 5, "A folded read": "it names no block and makes no holder, and it is refused before the initializer is read" is now untrue twice. A callback member used in code is read from the block (`FnSource::member`), and a C++ namespace-scope use reads the initializer early (`read_struct_init_early`).
   - 0078 "As built", Audits: "two blocking points, both closed .. and a re-read" must give GL3's result and what stays open. `notes/m4.8.md` "question 439's admission is closed": GL3's S2 and N5 leave a rest (the member's path).
   - Note: "the eight files of the session's two flips apart" should read "the session's eight flipped files apart".
**3. The page, besides finding 2.** Should fix:
   - "its contract may use it": `encoding.md` says a folded member read in a contract is refused where the structure also holds a callback, and callbacks are in the page's member list. Add the limit.
   - "a function that is given `&cfg` cannot also read `cfg`": it is so where its contract reads through the pointer (`const_stat_struct_lend_and_hold.c`); add that, and "or call one that reads it".
   - C++ `constexpr` structures are accepted, but this section never says so (invariant 8). One sentence, with the `static_assert` use.
   - The exit-3 list lacks a pointer that a call returned, lent to a function that reads the same object.
   The rest I read against the sources and found right, the slow whole-structure lend included (`orch/blow`).
**4. None holds the commit; all fail closed.** But 0078 says the remaining limits are in `encoding.md` and `notes/m8.md`, and the first four are in neither (0078 item 5 has them; the element's value is not named as a limit there). Add four lines to `m8.md`. Question 1528 has its home in `m4.8.md`.
**5. The message.** Not supported as written:
   - "`&g` and `&g.x` .. compared with NULL": `&g` only (finding 2).
   - "A contract that computes with a member knows its value": a scalar member; an element of a member array is still `overflow`.
   - "ended in an internal check .. It prints a case split there now" reads as closed. Add: "Left (exit 3): a `cerastes_live` lend, or a lend of a pointer from a call, to a function that holds the object too."
   - "GL2 (Opus) and a re-read of the fixes": GL2 found two blocking points in the lint, and its re-read one more. Say so, with what the final re-read gives.
   The other sentences are supported. No attribution trailer: right (`CLAUDE.md`).

**Checked:** the diffs of `doc`, the records and notes; part of `encode.cpp`'s and of `check.cpp`'s; audits G, GL2, GL3 and the src re-read; the logs named. My only run was the two lints over that one fixture (no prover, nothing written). **From reports:** the Viper and refusal comparisons, test results, contracts runs; `lower.cpp` I did not read. **Needs:** the two final suite logs and the re-read of the last lint diff.
