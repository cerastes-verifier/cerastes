**Proceed after the changes** (documents and message only; no code, test or lint edit). Q1, Q2, Q4, Q5 answered; of Q3 one point goes back to you, for the owner. `W`, `S` as in the brief.

## Before the commit
1. **Blocking: two page sentences are now false.** `doc/modules/ROOT/pages/verifying.adoc:1895` still lists "`static const` and `static constexpr` scalar locals" as rejected (against the new :1245). `:1919` still lists as rejected a function pointer that is "a `const` object other than a table, a parameter or a local". Say instead: a `const` structure of static storage that holds one, and a static `K *const *`.
2. **Blocking: the message's first paragraph is wrong.** Only file-scope scalars were named constants. `static const` scalar locals and `const` function pointers of static storage were refused where declared (the deleted pins: `unsupported_declaration` L9, L17; `unsupported_type` L15). And a `const` function pointer is always a block, not only where its address is taken (`encode_named_variable`; record 0078 item 4, fourth bullet).
3. **Blocking: the record does not name the two-pointer limit,** though the brief says it does. Item 4's "Listed limits" has Audit G1's note 3, not its should-fix 1. Add it: a pointer that may be K or L, in a loop or as a result outside `main`, exit 3. Add it to the page's exit-3 list too (`memory.adoc:2005`), since Commit 3 is a split point. Commit 4 removes both.
4. **Blocking: both lint logs.** Each must end `Ran <n> tests`, `OK` (no `FAILED`, no `errors=`), then `rc=0 <time>`.
   - `S/orch/test_lint_viper-gl1.log`: n about 3,178 (the earlier whole run); fewer needs a reason. The earlier failure (`HeldLendTests.test_the_rules_are_functions_...`) must be gone.
   - `S/lint-owner/test_lint_mutate.log`: it runs on `W/scripts` live, so nobody edits those files until its `rc=`. It started 14:10:49, after their last edit (13:31:03).
   - At 14:35 both showed dots only. The four lint files have the hashes of lint-owner's report.
5. **Should fix:** `questions.md` (1526) cites `internal/pending/s15/s2/t-f-g1.md`; that directory does not exist. Copy the kept reports there, in this commit.
6. After the page edits run `build_docs.sh` and both `check_doc_examples.py` forms again (`static-g1.log` is of 14:20). Stage the untracked files: `scripts/testdata/part_g1/`, both headers, both doc examples, the tests.

## Questions
**1. Nothing else is missing.** No soundness content. `W/src` equals g1a. No existing test file is modified; the only `expect:` lines that go are the four approved flips; no golden file changes; `src/` gains no `inhale` or `assume`. New tests: 306 passed, 0 failed, none changed since. Contracts: level 1, 22 same and 1 without a base build; level 2 (-O2), 10 same, 12 not built, 1 without a base build.
   Note: no lint run over the four `const_obj_local_ended*` Viper files is on record; the joint check covers them. `viper_mutate.py` is due after Commit 4.
**2. (a), settled.** Fails closed: a correct program gets exit 3, and the base refused `&K` outright. Condition: finding 3, and if Commit 4 does not land this session, the limit goes into the handoff with the drafts `S/test-mutator-b/drafts-g2/const_stat_scalar_either_*`. (b) would void the snapshot and need a re-read, for no gain in soundness.
**3. The clarification matches the code, but for one sentence; and one edit changes the rule.**
   - *Wrong sentence:* "no accepted program holds one without a block" contradicts the sentence before it (an unapplied `pure` body names `&K`, is accepted and has no block). Write "no encoded code holds one".
   - **To the orchestrator, for the owner:** item 4's own rule line now reads "a `reads` **or `cerastes_live`** atom or none"; the approved text (plan §3 item 4) has "a `reads` atom or none". That adds a listed place, outside the "Clarified" bullets. I see no unsoundness: such a callee gets only a liveness share, and `const_stat_scalar_keep_live{,_then_call}.c` fail with `permission`. But no Audit G1 probe uses `cerastes_live`.
     Do: restore the approved line, state the form as a deviation under "Clarified", ask the owner (recommend: keep it), and name it in Audit G's brief. Commit 3 need not wait. The alternative, refusing it, is a code change.
   - 0017, 0041, 0075: they say what the code does. 0076: right, but "one whose own address is taken" can be read as the function pointer itself, whose address is accepted; write "a `K *const *` whose own address is taken". Note: 0078's "Amends" header lacks item 4's four records.
**4. Besides finding 1, three should-fix wordings,** all in `memory.adoc`; no soundness content.
   - "to use one by its name reads no memory" is untrue of a `const` function pointer: limit it to integers, `bool` and enumerations.
   - "may be passed to a function": add "whose contract does not ask to own it" (an `owns` lend is rejected, `const_stat_scalar_reject_owns_lend.c`). "to take it in a contract" is rejected but for C's `*&hook` in the file's own contract (`const_stat_fn_deref_contract.c`).
   - The callback list's "Not supported yet" lost the `const` structure of static storage that holds a callback; it is refused until Commit 4.
**5. Commit 4, settled.** No soundness gap in what cerastes emits: S1 needs a clause that no lowering writes (Audit GL: 92 files stay clean with the narrower pattern) and a false `requires`. Fixing it now voids both running suites and needs its own re-read. Condition: S1 to S4, N2, N4, N5 stand in the state log as owed by Commit 4, S1 first with its `ro-cell-*` mutant class, and in the handoff if the session stops before.

## The message, other sentences
Supported: 34,516 files, the four flips, no other outcome changed, the lint's two older refusals, the audits. "The lint reads the new shape by its exact text" holds for the group, not for clauses (S1, S3): say "the group". No attribution trailer: right (`CLAUDE.md`).

**Checked:** the diff of `src/backend` and `src/vir`, `doc/`, the records, plan §2 to §8, both audits, the logs named. **From reports, not rerun:** the Viper and refusal comparisons, the auditors' probes. **Needs:** the two logs' last lines.
