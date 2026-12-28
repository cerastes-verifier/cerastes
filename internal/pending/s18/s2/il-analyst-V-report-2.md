# il-analyst-V report 2: the VIR and checker half of Part U, 2026-12-27 21:20 UTC

**Outcome: done.** `vir-selftest` of the tree with all parts in: 5880 lowering cases, 1876 rejection cases, **0 problems** [R] (`memrun $W/build/cerastes-vir-selftest $S/il-analyst-V/st-final`, output since removed). Format clean.

**Files (mine)** [R] (`git diff --stat`, 354 insertions, no line removed):
- `src/vir/vir.h`, `vir.cpp`: `Stmt::when/when_extent/when_head_only`, `Builder::chain_unfold_stmt`, `chain_condition`, `stmt_writes`, `condition_locals` (the shapes are listed above `chain_condition`).
- `src/vir/check.cpp`: `chain_condition_rules` (called by the Block walk): inserted `Unfold` over a chain, not `at_head`, `Bool` of the shapes, extent >= 1 inside the block and not ending at an inserted `unfold`, `head_only` only before an `If`/`Switch`, locals visible, none written or declared in the range. A `when` anywhere else, a range without `when`, and a `when` on a kept walk's head or step are errors. All name record 0073 item 19.
- Cases: `$S/il-analyst-V/reject-cases.inc` (3 positives, 29 refusals); il-analyst-L has merged it into `selftest_cases111.inc` and added the call [R] (`selftest.cpp:2232`; the diff against mine is layout only). Silicon verifies my 3 positives (`converted_constant`, `ghost_condition`, `write_behind_the_range`) [R].

**End to end** [R] (copy of `build/cerastes` of 16:11, silicon_timeout, probes `u1.c`, `u1b.cpp`, `u1g.c`, `u2.c`): `check_program` accepts every `when` the encoder built, no internal error; `lint_viper.py` on the four files: clean. The guards carry what T-U1 says: flags, comparisons, `-1`, pointer and ghost locals; dropped: `u > k`, `(int)l`, `a + b`, `-a`, `k & 1`, a cell, `x = 1, y = x && ...`, `have = have && ...`; `if (k > 0 && ...) { k = 0; }` keeps `k > 0`.

**The readers of VIR.** [R] (grep for `->when`/`.when`: only the builder, `check.cpp`, `lower.cpp` `inserted_unfold`; the rest named `when` is `KeepsClause`.)
- See `when`: the builder, the checker, the lowering.
- Right without it: `each_stmt_expr` and everything built on it (writes, uses, kept walks, `place_give_backs`), `Sequencer`, `GotoWalk`, `freeze_places`, `step_shape`: `when` has no effect, reads no memory, and reads only locals the statement behind it reads too (the encoder takes its terms from that statement). No pass copies a `Stmt`.

**Your question: may the encoder hang a term that shares nodes with the statement's tree? YES, share or build fresh, both are fine.** [R] Every identity-keyed set or map of the checker (`instance_ok_`, `chain_instances_`, `struct_pos_`, `shared_addrs_`, `visited_`, ...) and of the lowering (`shared_`, `place_nodes_`, ...) is filled by walks that never enter `when`: the checker's rule reads it by its own stateless recursion (`chain_condition`, `condition_locals`, `stmt_writes`; it does not call `expr()` on it), the lowering by `unfold_condition`, which looks nothing up by node. The one condition: the ENCODER must not hand a `when` node to anything that marks nodes, and a fresh `!x` or `a || b` over shared subterms is just a new parent. No pass iterates the Program's node arena.

**Notes, no decision needed**
- The checker admits a ghost local in any `when` (code cannot name a ghost, so the reader cannot put one there for a code statement); it guards an exchange only.
- `dec::range_of` throws on a function-pointer type: `chain_condition` refuses such a `Convert` first; the lowering's `Convert` arm relies on the checker for that.
- The checker cannot see that the range is the WHOLE source statement or that `C` is the right condition (either mistake costs a `permission`, never a verification: my first draft of `write_behind` had a too-strong `C` and Silicon said `permission` [R]).

**Counsel calls:** none. **Processes:** none left. Large scratch output removed; probes and the dump's sources stay under `$S/il-analyst-V/` (4 MB).
