# test-mutator-b report 3 (S11 session 1): Part U, the unit-switch sweep

**Outcome.** **No stop: no must-fail program verified, and no verdict changed at all** (680 programs, 1339 verify runs: 276 positives
verify, 404 must-fail programs fail). **But the claim in record 0065 is too strong as written**: 15 must-fail programs report a
different set of errors. 14 are the same on the pre-S11 base; the other is closer to its `expect:` lines with Part A. The table,
the counts and the commands: `W/internal/pending/s11/unit-switch.md`.

| class | programs |
|---|---|
| L: errors lost or gained in the loop or at its back edge | 6 (cell_write also has one lost after it) |
| A: an error after the loop no longer reported | 9 |

No user-facing check row is dropped (position maps of all 1339 pairs): only the internal one-object length rows go [R].

## For you to decide
1. **The claim's wording** for "As built": e.g. "no verdict changes; in 15 must-fail programs the set of errors differs, 14 as on the
   base". As written ("changes no outcome") it is false if an outcome means the error set.
2. **Whether the L class is a finding to fix in Part A.** The plan says yes for loop rows; I would not: none is new with Part A, none
   changes a verdict, 4 of the 6 are pinned false alarms (their lost errors were false), and the one new error (`ptr_step_..._wrong`,
   a read of `*start` while an owning global holds the interior pointer) is a fail-closed false alarm that predates S11: a line in
   `notes/m8.md`.

## Incident on the box: I exhausted its memory
My first run used `-j 48` with no memory limit. Each verify JVM grew to about 4.8 GB; within three minutes (about 03:30 UTC) RAM
was 249 of 251 GB and swap 43 of 43 GB. I killed my container; memory returned to 12 GB used. More than 30 drone CI containers of
other users had just started on the box. **Whether any of their processes was killed or slowed is not known** (I could not read the
kernel log; `s11-check` stayed up). Later runs had a hard container limit (100 then 130 GB; final run `oom_kill 0`, 82 GB seen). Load
reached 182 during the sweep and I capped my container's CPUs. For any later box run: give the container `--memory`.

## Other deviations
- **The appended function returns early after each failed `malloc`** (I changed `S/tools/unit_switch.py`): unguarded, it did not
  verify in 200 s. The first, unguarded sweep was stopped with no result; nothing of it is in the table.
- `apply` and `check` ran here (no Silicon) on a `git archive` of Commit 1, and only the 680 changed files went to the box.
- In my own box copy (never committed) I ran `git checkout -- tests doc` once to undo the first append. Nothing in `W`.
- Extra runs beyond the sweep: the 15 programs with and without the function on the box (58 runs), and on the base binary here (15).

No process of mine is left, here or on the box.
