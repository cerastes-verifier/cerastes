### Questions for the owner (after the fourth session of M4.5e1e2's continuation, 2026-12-01)

Each says first whether the matter is fail closed or unsound. **None is unsound: no wrong program is known
to verify.** None blocks the planning session. The full text of each is above in this section under its
number ("Questions of the fourth session …"). After 02:08 UTC the owner's overnight rule applied: each
question went to the advisor, then took the recommended answer; they are here for review.

1. **402, three dimensions is not complete** (fail closed: what is not built is rejected with a diagnostic
   and a pin). A three-dimensional array, and an array of structures with a matrix member, work as
   automatic locals; a parameter may take matrices. Not begun: the same shapes as globals, `static` locals
   and members, and a range over structures with a matrix member. The session stopped there because what
   was built still owed about six hours of tests, lint rules, audits and the full check, and the plan
   closes a session at twelve hours. *Taken:* stop, and give the rest to the planning session. *The
   alternative, which the owner chose in the third session:* run past twelve hours and build them here.
   *What to answer:* nothing, unless the next session should build these before a matrix of structures or
   after it; the planning needs to know the order.
2. **403, an audit round found a hole in the lint change accepted in question 400** (lint only: the
   verifier's verdicts do not pass through the lint). The owner accepted the lint's table keyed by structure
   type "as built", after audit round A1 had judged it "stands". A later round (L3) found that in a file
   with two structure types that have array members, a row of the trusted `program_start` method could be
   replaced by `ensures false` and the lint stayed clean; Silicon then verified the file. No test of the
   suite and no self-test case is such a file, so nothing was wrongly passed in practice. *Taken:* closed
   fail closed in the same session (the closing read confirmed it on 2,349 mutants: none clean). A file
   with two global arrays of structures of two element types is refused by the lint again, as it was
   before the session. *Alternative:* revert the type-keyed table whole.
3. **405, what that table still cannot tell** (lint only; listed, nothing changed). In a file with two such
   structure types, a trusted group restated WHOLLY at the other type's counts lints clean (a global
   `struct Q gq[2]` with `int a[2]` whose `program_start` rows say 5, the count of a second declared type; a
   declared function's range rows likewise). The emitted Viper holds no witness of which type a global's
   group or a pointer parameter has. Before the session the lint refused two-type files whole.
   *Recommended:* the planning places a change of the lowering that names the type in the emitted text, and
   the lint then ties each group to its own type. *Alternative:* revert the type-keyed table and keep "one
   such structure type per test unit".
4. **396, whole structure values at three dimensions** (fail closed: rejected). An element with a matrix
   member cannot be read or written as a whole (`t = v[i];`, `v[i] = v[j];`, `f(v[i])`, `return v[i];`); cell
   by cell, and through a pointer to the element (`t = *p;`), it can. The encoder's rejection is the only
   one and is a matter of scope (measured). *Recommended:* leave it for the planning. *Alternative:* none
   needed now.
5. **397, a range atom under a guard at three dimensions** (fail closed: rejected; NOT measured whether its
   Viper would pass the lint). `z == 0 || owns_range(a, n)` over matrices, or over structures with a matrix
   member, is rejected by question 384's rule; at two dimensions guarded ranges are accepted.
   *Recommended:* leave rejected until a session measures it. *Alternative:* have the next session measure
   it and accept it if the lint passes its Viper unchanged.
6. **404, a staging pin deleted** (invariant 1, for the owner's eye). `tests/memory/negative/
   matrix_reject_slice4_staging.c` pinned "three dimensions are rejected" in two rows; both forms are built
   now, each with a positive and an error twin, so both rows were lifted and the empty file deleted, as the
   third session did with six such pins. *Alternative:* restore the file with comments in place of rows.
7. **406, a late lint admission that skipped a tie** (lint only; closed before the commit). The rule added
   late in the session for a parameter whose matrix has one row (`int a[][1][3]`) skipped, at a row count
   of 1, the receiver-and-field tie every other count gets, so a permission row could be stated twice and
   lint clean. A last short audit read found it and gave a tested one-line change, which was made and is
   byte-identical to the auditor's copy; it was not read again as applied. *Alternative:* remove the
   one-row rule and list the shape as one the lint refuses.
8. **Three things at guard and amount sites of the lint, older than this session and unchanged by it** (lint
   only; audit L3, finding 7; the owner's under question 357): the row grammar admits a guard that holds no
   permission before a loop conjunct, a heap-free amount on a marked `assert` row, and a pair of permission
   rows that gives one field twice. *Recommended:* a lint session tightens them with the regrouping
   weakness that is still open at `alloc_struct_*` and `copy_arr_*`. *Alternative:* list them.
9. **The third session's questions were never answered** (their section had been dropped from this file by
   a git client's merge; it is restored above): 374 with 391 (the lint's guard-shaped branch), 382, 383, 384
   (three shapes rejected that verified in audit probes), 377 and 381 (two listed rejections), 393 (a
   segmentation fault on a by-value structure of about 4,095 members: fail closed, no diagnostic), 394 (a
   false alarm at a call). In each the recommended default is what is built today.
10. **395 and 400 were answered in the session** ("Follow recommendation for 395"; "400: accept as built");
   398, 399 and 401 need no answer (two wording choices; how the lint's per-type runs are combined; a
   question that measurement dissolved).
11. **Pushing and merging** (§2, step 1): `main` is two commits ahead of `origin/main`, and this branch
    fast-forwards it. Merging turns macOS CI green again.
