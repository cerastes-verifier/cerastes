# Auditor report A-4: re-read of the last fix round before Commit 1 (M4.5f4 session 1)

Snapshot `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/audit-A4` (7740d26e), scope `git diff b8827f41 7740d26e -- src scripts tests internal/decisions/0071-recursive-owning-fields.md`. Binary under test: `build/m4.5f4/s1/c1/bin/cerastes` (byte-identical to `build/cerastes`, `cmp`). Nothing edited or committed; advisor not called; all scratch under `/tmp/claude-1000/a4/`; no process left running; snapshot `git status` still clean.

**Verdict: no blocking finding.** Checks (1) to (3) HOLD; (4) HOLDS for the source, with the four edited `expect:` headers as the one item needing your confirmation. Two should-fix, three nits.

## (1) Folding P(null) more than once cannot hide a token, a block or a list: HOLDS

Argument, read off the emitted Viper (`/tmp/claude-1000/a4/B.vpr`, `/tmp/claude-1000/a4/x/w7.vpr`):
- `PL_node__0(p)` has the body `(p != null) ==> ...`, so `fold acc(PL(null))` consumes nothing.
- Every row that takes `perm(PL(x))` as evidence is either guarded by `x != null` (nested held row, value rule of a store) or is the held row of a list that is empty when `x == null`.
- The only upper-bound use of the permission is the outer guard `perm(PL(a)) < write`. When surplus `PL(null)` makes it false for a null `a`, the rows it skips are all guarded by `a != null`.
- The pair row is value-based (`a != b`), not permission-based. Two non-null heads are separated by the guarded liveness permission in the contract; both-null fails the pair row.
- Both leak rows are unchanged: `forperm t [t.tok]`, and `forperm x [PL(x)] :: x == null || exemptions`.
- Each inner null fold is +1 then -1 (the node's fold consumes it), so the change only stops the node's fold from consuming a null unit that belongs to another site.

Adversarial probes in `/tmp/claude-1000/a4/x/`, all on the frozen binary. Every wrong program fails; the three controls verify.

| Probe | Shape | Result |
|---|---|---|
| w0, w5ok, w13 | controls: two null folds at one call / one return, correct | verified |
| w2 | extra fresh node beside two null folds at a call | `leak` at the closing brace (token row) |
| w5 | third node beside two inner null folds at the return | `leak` (token row) |
| w9 | list dropped by `n->next = NULL` after a call | `leak` (list row) |
| w11 | `free(k)` of a node that still owns a folded list | `leak` (list row) |
| w6 | one node under `s->head` and `n->next` at the return | `permission` (pair row) |
| w7 | the same at a call | `permission` (pair row) |
| w10 / w10s | shared tail, both site orders | `permission` at the call in each order |
| w12 | handed-over node stored again | `lifetime` + `permission` at the store, `permission` at the return |
| w4 (in `/tmp/claude-1000/a4/w/`) | unowned pointer stored while two `PL(null)` are held | `lifetime` + `permission` at the store |

Not examined: a written `CERASTES_FOLD` over a list (item 9 says it takes the same step; the lint calls its spelling Commit 2's) and predicate loops (refused in Part A).

## (2) Probes and new tests: HOLDS

- `A.c`: `A.c:40: error: precondition` plus the note at `:25`. `As.c`: the same. `B.c`: `permission: passes the same pointer for the list s->head owns and the list n->next owns` (the pair row).
- All 16 added or modified `tests/memory` files match their `expect:` lines, category and line, on the frozen binary. This was `cerastes verify` in the default C mode only; the C++20 mode and the `native-ok` lines were not run.
- The six `tests/viper-smoke/memory/s58_a_null_leaf*.vpr` files match under Silicon with `--exhaleMode=2`: four verified, and the two `_fail` files fail at the nested held row. I did not compare the reported line with the `@ L124` / `@ L132` in their headers.

## (3) The lint: HOLDS

Run with the worktree's `scripts/lint_viper.py`, which is byte-identical to the snapshot's; the snapshot directory has no `build/tools/viper-tokens.jar`, so its own copy refuses.
- **Accepts the emitted guard:** 6 emitted files clean (B, A, As, w0, w5ok, w13) and the 4 fixtures clean.
- **Refuses the old guard:** the old conjunct re-added to all four null folds of `B.vpr` gives 24 problems ("holds no brace besides the null instance's fold", "stands only as the last line of a fold on demand"). The real output of the previous binary (`build/m4.5f4/s1/s1fix/bin/cerastes` on my Apos.c) is refused too, 30 problems.
- **Refuses a bare null fold:** outside a fold on demand 15 problems (the first is the bare-fold rule); inside one without its `if`, 8 problems.
- **Refuses weaker guards:** without `perm(link) > none`, 5 problems; `if (true)`, 5 problems.
- **Fixtures are the emitter's output:** `list_pair.vpr`, `list_two_returns.vpr` and `list_bare.vpr` regenerate byte-identical from their `.c` files (minus the three header lines). Their maps are identical once my `/tmp` path is renamed to the original source name. `list_stack.vpr` and its map are byte-identical to the frozen self-test's `listpl_stack` (4245 lowering, 940 rejection, 0 problems). No `list_*.vpr` fixture holds the old conjunct.
- Not run: `test_lint_viper.py` (mutants N1 to N9); I read the N2, N3 and N8 changes in the diff only.

## (4) Nothing else changes behaviour: HOLDS for the source, one item to confirm

- `src/vir/lower.cpp:9987-9992`: only the last conjunct and `null_unit` are removed.
- `src/vir/check.cpp:537-539`: message text only. Its only consumers are the substring `"makes the struct own itself"` in `src/viper/selftest_cases23.inc:194` and `:203`, which still matches.
- `src/backend/encode.cpp`: the S1 hunk, covered by A-3, not re-read.
- I did not re-run the il-analyst's whole-suite Viper comparison (8854 identical); my own evidence is the four fixtures and the 16 tests.
- The `expect:` lines of four tests changed in this round; see finding 2.

## Findings

1. **should-fix: no must-verify test pins the fix.** `tests/memory/own_list_call_stack_and_node.c` also verifies on the previous binary with the old guard (I ran it). The swapped negative gave `precondition` under the old guard too, per il-analyst report 9. So `tests/memory/negative/own_list_call_requires_next_null.c` is the only test in the suite that separates the two guards, and only by error category. A ready positive is `/tmp/claude-1000/a4/p/new/Apos.c`: `create_stack()`, a node whose `next` is a one-node tail, then `push_node(s, n)`. It gives `verified` on the frozen binary and `Apos.c:47: error: permission: calls push_node, which needs the list s->head owns` on the previous one. It needs a `native-ok` check before it is registered.

2. **should-fix (invariant 1): four `expect:` headers were edited after the first run.** All four stay must-fail, and all four match the binary. Their own header text and test-mutator report 10 say three still await your confirmation; `internal/questions.md:1637` asks for each first-run correction in the status entry.
   - `tests/memory/negative/own_list_create_next_unset.c:1-2`: the only one that drops an expectation (`leak` removed, three errors become two). The program still fails with `uninitialized` and `permission`; the header cites item 12's exemption.
   - `tests/memory/negative/own_list_create_head_unset.c:1-3`: two `permission` added. Its header says "NOT decided by the record", though the record's item 4 text added in this diff now covers it.
   - `tests/memory/negative/own_list_store_through_alias.c:1-3`: `lifetime` and a second `permission` added.
   - `tests/memory/negative/pred_two_chunks_alias_unheld.c:1-2`: `lifetime` added.

3. **nit: two smoke fixtures pin the removed guard.** `tests/viper-smoke/memory/s58_a_null_leaf.vpr:124` and `s58_a_null_leaf_preheld.vpr:125` still carry `&& (perm(PL_node__0(null)) < write)`. Record 0071 item 8 now cites the glob `s58_a_null_leaf*.vpr` as evidence for the new guard, but only the `_nowrite` pair has it. Narrow the citation or mark the two as the superseded guard.

4. **nit: the two-claimant shape has no durable Viper-level fixture.** `A_noconj.vpr` lives only under `build/m4.5f4/s1/fa/diag/`. The C tests cover it, so this is optional.

5. **nit: a stale header comment.** `tests/memory/negative/own_list_create_next_unset.c:6` still says "three errors at the `return`" in its pre-registration sentence, beside the correction to two.

Reproduced: A/As/B; the 16 C tests (C mode); the 6 smoke files; the lint on emitted files, fixtures and 5 mutants; the regeneration of the 4 fixtures; the self-test counts; old against new binary on the suite positive and on Apos.c.
Not reproduced: `test_lint_viper.py`, the C++20 and native runs, the whole-suite Viper comparison, `viper_mutate`.
