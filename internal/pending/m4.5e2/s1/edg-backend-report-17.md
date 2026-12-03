# edg-backend report 17 (Task 13: internal/encoding.md for Parts A and B), 2026-12-02, late (documents only)

## What I did
Wrote the text of what M4.5e2 session 1 built into **internal/encoding.md** (the only file changed; 85 lines added, 0 removed, `git diff --check` clean; not committed). Everything was read from the tree of **refs/tmp/e2-jb2** (extracted with `git archive refs/tmp/e2-jb2 src` into the scratchpad; the worktree's own src/vir is older than e2-il18), against record 0065 items 1 to 6 and reports 13 to 16 and il-analyst-3 report 2 and il-analyst-4 report 2. No box run, no src, tests or scripts change.

| Section | Where | Lines added |
|---|---|---|
| §2 (VIR) | one bullet after "Three index steps": `ElemForm {Subscript, Add, Sub}`, `Expr::elem_form`, `Builder::elem_addr(..., form)`, `PtrDiff` and `Builder::ptr_diff` (fields, result type), and six numbered things `check.cpp` requires (position `Body`/`LoopCond`/`Assert`; `pointer_pair_rules`; row-pointer refusal (479); the `Binary` refusal; sequencing of a `PtrDiff`'s operands; `elem_key` false for `Sub` and the `ArrayCopy` backstop) | 14 |
| §3 (lowering) | one bullet with six sub-bullets at the end of §3: rows of `p + i`/`p - i`, `p - q`, orderings, Flips P, updates (`compound_value`'s pointer arm; Assign/AssignE/Store/StoreE only, trap 6), a stepped owner | 30 |
| §8 (encoder) | a paragraph with seven bullets at the end of the file: the two gates and where each is read; the position and the folded-constant rule; what each case builds; the rejections with homes; `--strict-init` and a stepped marked pointer; the copy guard; the stepped owner | 41 |

Each rule cites its record item and question (2, 3, 4, 5, 6, 7, 10; 451, 469, 472, 474, 475, 476/477, 478, 479, 480, 481, 482, 483, 484, 485).

## Trusted methods
**Parts A and B add no trusted method.** Read: `src/viper/prelude.cpp` is not in the diff; `git diff b9a35f5c refs/tmp/e2-jb2` over src/vir, src/backend and src/viper (non-self-test) has no added line that emits a method, an `inhale` or an `assume`; the changed src files are encode.cpp, check.cpp, lower.cpp, vir.cpp, vir.h and the self-test. So doc/modules/ROOT/pages/dev/soundness.adoc's list of trusted methods is unchanged, and I did not edit it.

## What I could not confirm, or stated on the record's word
1. **The owner-alias gap** (a step through an `int **` into an owning member or global reaches no value row at the update): stated as the record 0065 item 18 / question 483 says; I did not re-read `owner_alias_rows`.
2. **The two owner results** (`leak` for an owning local, cell, global and a local structure's member; `permission` for an owning member reached through a pointer): the first is il-analyst-3's measured finding (report 2, trap 10), the second is record 0065 item 6's text; I read no lowering code for either (the encoder adds no owner rule: `pointer_update_target_ok` checks pointee, struct limits and the mark only).
3. **Sequencing of updates** (`*p++ = *p`, `p = p++`, `*q++ + *q` are `unsequenced_modification`): I read only the `PtrDiff` arm of the Sequencer in check.cpp; the update cases are il-analyst-3 report 2 B2 and the rejection rows I ran in report 15 (`ptr_step_reject_unsequenced`: L12, L18, L25). Not written into §3 beyond that; say if you want a sentence.
4. **C++'s `null + 0`, `&*(p + i)` and the folded `&g + 1 == &h`**: written as the record's listed limits (it states the measurement); I read the encoder code for the folded-constant gate only.
5. **The gates' final value in Commit 4**: §8 says both are `true` at e2-jb2, which is what the file's tree holds; the worktree's encode.cpp still has both false until the orchestrator takes e2-jb2's.
6. The self-test's counts (3725 cases, 27 `e2b_*`) are not written into encoding.md (the file has no such count anywhere I looked); they are in reports 13 and 15.
