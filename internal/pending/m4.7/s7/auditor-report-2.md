# Re-read B1R (M4.7 session 7), auditor on Opus

**Verdict: the fix is sound, and the lint of B1 accepts no row weaker than item 23's. There is no blocking soundness item.** Two should-fix items would turn `check.sh` red if B1 landed as it is: a failing unit test in the lint patch, and a draft test whose Viper the lint refuses.

- Time: 15:12Z to 15:35Z.
- I read or ran everything below myself unless it is marked [I] (inferred).
- `S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`.
- `A` = `/tmp/claude-1000/s/322064495391/scratchpad/b1r` (temporary; copy what you want to keep). It holds the probes `p/` and `p2/`, their outputs `out/` and `out2/`, and the mutators `mut.py` and `mut2.py`.
- My role may not write into the repository, so there is no report file in `S`; this message is the whole report.

## Blocking
None.

## Should fix, before B1 lands

**1. The lint patch has a failing unit test.**
- **Where:** `scripts/test_lint_viper.py:1325` in the patch, `RefLoopTests.test_the_cell_is_a_local_s_allocation_handed_out_by_address`. I ran the class: 14 tests, 1 failure. The lint-owner's own log shows the same failure (`S/lint-owner/b1_test_lint_viper_4.log`).
- **Cause:** the test expects "neither the cell of an address-taken local". The B1 rule says "is not the cell of an address-taken local". The expected text is probably B2's wording, left over when B2 was stripped out [I].
- **The lint itself is right:** it refuses that mutant.
- **Fix:** correct the expected phrase in the test.

**2. The lint refuses the Viper of a B1check draft.**
- **Where:** `S/test-mutator/B1/tests/memory/negative/pred_addr_getter_check_guard_false_alarm.c`, in both modes, three problems at line 317 of its `.vpr`.
- **Emitted form:** `assert G ==> (perm(P(v)) > none)`, then a `check` with `(perm(P(v)) > none) ? pg(v) : 0`.
- **Not new:** the unpatched lint refuses it too. It also refuses the plain-local form, `check(k == 0 || nodes_count(head) == 1)` (Audit B1's `cc04`), whose Viper is identical on base and b1f.
- **Decision for you:** teach the lint exactly this form, with a mutant for a dropped guarded row, or keep the draft out of the set. I would do the first, since the encoder already accepts such programs.

**3. The record and `internal/encoding.md` do not say what the fix accepts.**
- Item 23 refuses every outward `goto` beside a cell left in the frame. The code is narrower in one direction:

| Framed cell | Does the `goto` leave its block? | b1f |
|---|---|---|
| declared before the loop | either way | refused |
| declared after the loop | yes | refused |
| declared after the loop | no | accepted, rightly (`g02`, `g03`, `k03`) |

- **Fix:** one sentence in each document.

## Part 1: the fix (`declared_around`, `jumps_out_of`, `holds_labels`)

**Why it is right**
- `goto_problems` (`check.cpp`) accepts only forward jumps to a label that is a direct statement of an enclosing block.
- So the blocks that a jump leaves are exactly the enclosing blocks that do not hold its label, which is what `holds_labels` tests. With several labels, a block that lacks any one of them is left by some jump.
- The lowering's `leave_to` ends the same blocks.
- The change only adds refusals. A missed one would fail at the `lifetime` row.

**False `lifetime` errors that are now refusals.** In all of these b1c gave the false `lifetime` error and b1f refuses at the loop with item 23's text:
- a late cell in an inner block, or in the middle one of three;
- two `goto`s with different labels;
- `do ... while (0)`;
- nested predicate loops, and an ordinary loop inside a predicate loop;
- an unconditional `goto`;
- two late cells;
- a named cell beside a late one.

A `for` loop, an outer `for` and C++20 are also refused. I have no b1c result for those.

**Correct programs that verified on b1c and are refused now.** I found one class: the `goto` can never run, and a late cell stands in a block that it would leave. It fails closed.
```c
{ CERASTES_INVARIANT(nodes(cur) && 0 <= i && i <= k) CERASTES_DECREASES(k - i)
  while (i < k) { if (i > k) { goto out; } ++i; }
  struct node *late = create(); push(&late, 1); dispose_ref(&late); }
out: nodes_dispose(cur);
```
This is `g14`; `g09` is the same in a `switch`. A cell declared before the loop already behaved this way, so I would leave it.

**Still accepted and verified, rightly**
- a late cell in a sibling block, or in the other branch of an `if`;
- a late cell after the label;
- a declaration without an initializer that the `goto` passes over (C23 and C++20);
- `break` in place of `goto`;
- a label inside the outer loop's body;
- two loops of which only one jumps.

I built 14 of the verified probes with gcc and clang under ASan and UBSan; each exits 0.

**Wrong programs: none verifies**
- reading or pushing the skipped cell (`uninitialized`);
- a leak of the late list or of `cur` (`leak`);
- disposing of `cur` and then jumping (`permission`);
- wrong facts at the label (`check`);
- `check(1 == 2)` before the `goto`, after the label and at the end: reported each time, so those paths are not vacuous.

**Not reachable:** a cell declared in an `if`, `switch` or `for` header is refused by older rules on both builds.

**Unchanged output**
- All B1 drafts in both modes (96 `.vpr` files) are byte-identical between b1c and b1f. Only `pred_addr_loop_reject_goto_late_cell.c` differs, and it is now refused.
- The 7 existing tests that have a `goto` and a predicate are identical too.
- VIR self-test on b1f: 5218 lowering cases, 1607 rejections, 0 problems. The one new `.vpr` file is `ref_local_goto_beside_late_cell`, which verifies in Silicon.

## Part 2: the lint of B1

I audited `S/part-b1-lint.patch` (sha256 `6645125f…`), applied to b1f in my scratch directory. Its `lint_viper.py` equals the one in the lint-owner's tree.

**My mutants**
- 668 single mutants over `pred_addr_loop_build`, `_filter` (two instances) and `_strict` (two predicates). 14 of them leave the text unchanged.
- 52 more, mostly multi-line, which also cover `_beside` (a framed cell), `_nested` and `_jumps`.

**Every form you named is refused**
- **Framing row:** dropped, moved after a row that reads the cell, weakened, or over another cell.
- **Separation row:** dropped, for one instance of two, doubled for one, over another cell, made trivial, or moved.
- **Exemption:** `x ==` a temporary, a snapshot, the cell's address, the guarded read, `null`, or `true`.
- **Unit:** over the guarded read, at another amount, or before the lines that carry the cell.
- **Second instance:** a second cell.
- **Leak rows:** any one missing or widened, or any row after the first of them.
- **Also refused:** a getter as the measure, a category other than `permission`, the `continue` label moved below the rows, a framed cell in an exemption, and a cell carried beside an instance over something else.

The messages I read name the right rule, often as the only problem.

**What survives, none of it weaker than item 23**
- `:: false` as the exemption, which is stricter.
- A getter in the invariant over the bare read of the cell, which fails loudly if the cell is not held.
- Four lines of record 0038, dropped: the back-edge row `perm < kv`, the `kv > none` rows, the flag line, and the value-kept line. The unpatched lint does not require them in ordinary loops either. If the encoder lost one, I expect a loud failure in Silicon [I]. A presence rule could go to M8.
- The unit dropped together with all its rows, which leaves an ordinary loop.

**The patch's own mutant classes:** all ten, on my files: 289 mutants, 0 accepted.

**False refusals:** I linted 148 real files (the B1 drafts, my probes and the `ref_*` self-test cases). Only the draft of should-fix 2 is refused.

## Not reached
- **`test_lint_mutate.py RefClassTests`:** my run hit its 170 s limit without a result. Running the classes directly, as above, stands in for it.
- **The full lint suites and the base corpus:** I read only the lint-owner's logs. The viper shards are done with the one failure above. `test_lint_mutate` shard 1 and the corpus had not finished when I looked.
- **An `ERROR` in the lint-owner's `b1_test_lint_mutate_0.log`:** `shard.py` appears to lack a `__main__` guard, so a child process re-ran the suite [I]. The outer run ends OK.
- **B2**, `--strict-init` and `--strict-owner`, and a full regeneration of the test suite with b1f.

## Runs
- 102 `cerastes verify` runs and one direct Silicon run, all through `memrun`, at most 4 at a time; none hit a memory or time limit.
- The regenerations, the self-test and the lint started no full Silicon run.
- No process of mine is left, and I wrote nothing in the worktree.

