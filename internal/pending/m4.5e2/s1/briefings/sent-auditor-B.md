You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

This is audit round B of M4.5e2: Part B, pointer updates (`p++`, `++p`, `p--`, `--p`, `p += i`, `p -= i` on a pointer
local, a parameter's copy and a pointer cell: `*pp`, `s->p`, a global pointer, an element of an array of pointers, an
address-taken local; `*p++ = v`), record 0065 item 6. Part A (values: `p + i`, `p - q`, orderings) was audited in
rounds A and A2 (reports in the session worktree's build/m4.5e2/auditor-report-A.md and -A2.md; it is committed as
10c2f460); do not re-audit it except where Part B touches it. Flips P's message change has not been read by any round:
item 8 below.

The snapshot is refs/tmp/e2-jb1 (f91ade1045) in the worktree
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit (detached; checked out at it) and in the box
lane ~/cerastes-e1e2/audit (built from the same commit). Drive the lane with
`cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s1 && . build/m4.5e2/box.env &&
scripts/box_lane.sh run audit sh -c '<command>'` (you may read the session worktree m4.5e2-s1 but never write it; the
lane's job count: `scripts/box_lane.sh quota` (4 outside 21:00-05:00 UTC, 32 inside); never pass a larger -j, one run at
a time; stop a probe that passes ten minutes and report it as a timeout). In the lane, `build/cerastes verify <file>
--keep-vpr` runs one program (`--strict-init` for the marked rules); `python3 scripts/run_tests.py -j <n> <files>`
runs tests.

The round's subject:
- the encoder's Part B half: `git diff refs/tmp/e2-edg03 refs/tmp/e2-edg04 -- src/backend/encode.cpp` (+117 -2:
  the flag kPointerUpdates, is_encoded_assignment_kind and operation() for eok_padd_assign/eok_psubtract_assign,
  assignment_parts' increment and compound branches for a pointer target, pointer_update_target_ok, the `bool += p`
  refusal, the marked-target refusal under `--strict-init`) and the row-pointer update refusals added later (e2-edg08,
  report build/m4.5e2/edg-backend-report-8.md); in e2-jb1 the flag is true;
- the lowering's Part B: `git diff refs/tmp/e2-il15 refs/tmp/e2-il16 -- src/` (vir.cpp +21 -2: the pointer arm of
  compound_value through which the eight Builders build `Assign(x, ElemAddr(Local x, rhs or 1, Add|Sub))` and the
  store forms over a shared Deref; selftest_cases41.inc: 27 e2b_* cases; selftest_cases40.inc's A0 cases re-pointed);
  il-analyst-3's report build/m4.5e2/il-analyst-3-report-2.md, Part B section, has its decisions and mutations;
- the tests: tests/memory/ptr_step_*.c and tests/memory/negative/ptr_step_* (24 files; build/m4.5e2/test-mutator-
  report-4.md, -9.md, -10.md); the joined proof: build/m4.5e2/edg-backend-report-13.md.
Read first: record 0065 items 2, 3, 6 and 18 (internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md, in the
session worktree; questions 468 to 480 settled), the plan's section 5.1 traps 6, 9 and 10 and section 8's audit list for
Part B (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md), record 0039 items 3 and 5, record 0052 item 3,
record 0054 items 3 to 6, record 0042 (markers).

This round, B (the plan's list, with what the session added):
1. **Trap 6 first:** every update kind (the four increments and the two compound assignments, as a statement and as a
   value, on every target) is built as an Assign, AssignE, Store or StoreE and nothing else, so `assigned_params` and
   `settle_strict_init` see it. A stepped `ref_to_uninit` or `must_init` parameter that is then passed on must be
   `uninit_ref_initialized` under `--strict-init`; a stepped marked local, global or member is refused at the update
   (question 475). Any update form that escapes them, so that a moved marked parameter is accepted as "passed
   unchanged", is unsound: blocking.
2. **Item 18's owner write paths that Part B adds:** an update of an owning pointer must be reported (as built, `leak`
   at the update for a local, a cell, a global and a local structure's member: the ending row comes before the value
   row; record 0065 item 6 as amended). **An owning member stepped through a pointer (`p->q++`, `q` an owning member)
   reported `leak` only at the function's closing brace in a frozen-build probe (test-mutator report 10): read that
   path, and probe whether any program steps an owner and keeps an interior pointer in it unreported (an owner holding
   `&blk[1]` at a `free(owner)`, at a return that hands the owner on, at `main`'s end). Unreported is blocking.** Also an
   owning local stepped in a loop.
3. The old value of a postfix form (`r = p++` gives the old pointer; `*p++ = v` writes through the old one), and the
   prefix forms' new value, in both modes (C++ makes the prefix and compound forms lvalues).
4. A cell target's rows: `(*pp)++`, `s->p += 2`, `arr[1]--`, a global pointer, an address-taken local: the item-2 rows
   (null, lifetime, out-of-bounds with one past the end allowed) on the new value, formed after its bound row, never
   before (trap 9), and the cell's own permission row.
5. Sequencing: `*p++ = *p`, `p = p++`, `*q++ + *q` rejected (`unsequenced_modification`); `*q++ = *p++` over two arrays
   accepted; an update beside a call that may change the cell.
6. The rejections: `bool += p` (C++), `void *` and function-pointer updates (C), row-pointer updates (`m++`, `m += 1`),
   and any IL oddity probe P86 (a) found (il-analyst-1's report build/m4.5e2/il-analyst-report-1.md, row (a)).
7. Loops: a pointer the loop steps, with `q == &a[i]` in the invariant (works), and without it (must not verify a
   wrong read).
8. **Flips P's diff, a short read** (it is in this tree but no round has read it): `git diff refs/tmp/e2-il14
   refs/tmp/e2-il15 -- src/` (lower.cpp's `permission` message at `deref`, `store`, `cell_write` and the leaf-store
   loop gains ", or `<ptr>` may be one past the end of its object"; record 0065 item 3, question 469). Check that the
   clause is keyed on the VIR node (a place reached by dereferencing a pointer value with no bound row before it),
   never on the message text; that no assert or `.vpr` line changes (edg-backend's report 12 measured 0 `.vpr`
   differences over 7,708 programs and 3,698 cases); and that a `p[i]` place and a place by name keep the old text.

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind it. Then:
any wrong program that verifies (with the program); any internal error; any rejected form that is accepted; any
`internal` row a wrong program can reach; what you did not read. Mark each finding blocking, should-fix or note. Put
your probe files under build/audit-B/ in the lane AND keep a copy of every probe source in the Mac scratchpad
directory your environment gives you (or in your final message), so a lane loss cannot lose them; you cannot write into
the worktrees. Return the full report as your final message (the orchestrator saves it to
build/m4.5e2/auditor-report-B.md).
