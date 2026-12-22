# Audit X, second round (M4.7 session 2, Part X before Commit 2). Time box: 40 minutes

You are the soundness-auditor, a fresh instance. Read-only: write only under `$S/audit-x2/` (shell heredoc; the report as
`report.md`; a wrong program that verifies goes in at once). `W=/home/mborland/Documents/cerastes/cerastes/.claude/
worktrees/m4.7`, `S=$W/build/m4.7/s2`. Read `$S/briefings/common.md`, record `$W/internal/decisions/0076-function-pointers.md`
item 8 (the bullets from "Handed-out `static` locals" on) and Consequences, `$S/auditor-report-3.md` (round 1), `$S/advisor-report-4.md`
(the rule's reasons and conditions). Never call the advisor. Snapshot, worktree, binaries: `$S/snap-x2`, `$S/audit-x2-wt`,
`$S/frozen/x2/`; the diff to read: `git -C $W diff $(cat $S/snap-x1) $(cat $S/snap-x2) -- src` (and against HEAD for the whole part);
at most 2 verifier runs at a time.
**The claim to attack:** a permission on a `static` local that a function without a body carries leaves this unit only through a
covered output of a function with a body ("handed out"); so a local nobody hands out may be believed different from what a
function without a body returns, and a handed-out one is refused unless every output that could be it or a part of it is covered
in full.
1. **Round 1's W1 and the advisor's two forms**, each in two units (this unit on the new build: refused or `check`; the other unit
   verified): the nested structure, the array element, the whole object through a load (`owns(**r)`, `owns(*r->b)`), a `reads`
   hand-out, a `live` one. Then your own: an array of structures, a two-dimensional member, a structure in a structure in an
   array, an enumeration or `bool` leaf, a typedef, a pointer member's pointee, a C++ class member, `const`.
2. **Another way out for the permission** than a covered output: a parameter (`if (p != &s) abort();` under `ensures(owns(*p))`), a member
   of a returned structure, an out-parameter, a global, an `owning` parameter or result, a predicate instance, a list predicate, a
   range atom, an argument under `reads`, a function pointer's implementer that returns `&s`, a `static` function that hands out
   behind an exported one, a function with a body that is never called, one whose body calls a declared-only function (the
   wrapper), recursion between two that hand out.
3. **"Handed out" computed too narrowly:** `cov_of`'s test against the helper's (`src/vir/vir.cpp`): do all of `cov_of`'s callers and
   `closure_cover` follow; is it computed after every function's atoms are final; the encoder's and `check.cpp`'s answers equal;
   the dispatcher (its cover is Part A's: does any wrong program follow from its being different?).
4. (B) and (A) after the narrowing: a double free, a leak not reported, a use of a freed block, with a local that the rule now
   accepts.
5. `init_state(&st)` under `owns`, `reads`, `live`, the address of a member, an element, through a structure argument: is any accepted?
6. Correct programs that round 1 saw rejected: which are accepted now, which are not (say how common).
**Run for the owner's file, whatever they give (older holes, not findings):** the two programs of `$S/drafts/questions-owner.md`,
question 726 (`where()` twice in another unit with `a != b`; `poke(where())`), on the new build and on `$S/frozen/base/`: output of each.
**Known, not findings:** `$S/il-analyst-c/probes/p2.c`; an internal error with two handed-out locals of one type; the slow shape.
