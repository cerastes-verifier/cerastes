# test-mutator report 1 (S15 session 6, Step 0)

**Outcome: T-F done; it changes the plan's scope before Commit R6.** On the base no heap array of structures exists for any element type, and `cerastes_owns_block(p, n)` is not built in user code. So these have nothing to open or to name:
1. §2 row E "in C a view of several from malloc, calloc, realloc, with owns_block(p, n) and free", and §3 "The heap (C)": counted structure allocations are M8 (0065 item 20), `calloc` of a count and `realloc` are not built, and a heap structure with a member array of structures cannot be freed (0064 item 15).
2. 1552's message and ways out name `cerastes_owns_block(p, n)` (0065 item 21, not built; m8.md 329).
3. The flip `const_mem_reject_array_heap.c` is not refused by a gate: its `malloc(2 * sizeof(struct item))` is refused by the literal-count rule, so it stays `rejected` at L17 after the part (plan: "seven give verified" is then six at most; _global is the file that is deleted).
4. A fourth gate, not in §1: `encode.cpp` 9830 (a counted `owning` parameter over such elements, pinned by `const_mem_reject_owning_range.c`, a function without a body). §3's positive list does not name a counted `owning` parameter with a body: say whether it opens or stays refused.
5. No other existing test or doc example names a gate (836 `rejected` files with `const`, raw texts grepped).

**Base findings, not this part's:** a pointer walking a local array of structures under a written `owns(*c)`, without any `const`, ends in an internal error ("cerastes bug ... might not hold", exit 3): `S/test-mutator/probe/walk_base.c`. By T-W's rule the walking pointer keeps its pin; il-analyst-W should know.
**For edg-backend/il-analyst:** the computed-pointer twin cannot isolate `has_new_pointer_cells`, since record 0084 C1 (a) already refuses computed nulls and addresses for non-`const` arrays (measured). Is question 2018's silent site still reachable?
**1558:** only `cerastes_forall` over such a range (contract, `check`, loop invariant, local and global array); a `pure` application over a range of structures is refused without `const` too.

**Run:** 49 drafts in `S/drafts/` with `expect:` lines, row reasons in `S/t-f.md` §5. Their copies without `const` were run on `S/frozen/base` in both modes: every difference from the draft's expectation is the `const` one (stores and refusals are accepted; values that only a `const` leaf keeps are lost). The drafts themselves are not run (the base refuses them). One batch of 8 files used 4 jobs, one above my share of 3. Nothing under `tests/` changed; `counsel` not called.

**Open:** the orchestrator's answer on points 1 to 4 (scope and rule text); Part E tests start when a build has the forms.
Files (absolute): /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6/t-f.md, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6/drafts/, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6/test-mutator-state.md, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6/test-mutator/mkdrafts.py
