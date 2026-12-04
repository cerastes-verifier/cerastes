# edg-backend report 10 (instance 9, Task 11; all runs local)

## (a) Composition
- refs/tmp/e2-edg52p = 99ebbcb6c5d9e1fbbe26f204bc6582ad370fe4a7: tree of refs/tmp/e2-il66 (3dcab523) plus encode.cpp with kPointerArithmeticAnnotations {true} and kOffsetAtomsLowered {true}. PROBE ONLY, never a commit candidate. Made by build/m4.5e2/edg/snap52p.sh from the session worktree's closed encode.cpp, blob a25401c1baafd4a66f5baa044830ae6f3a193fce (unchanged since e2-edg49/50/51); the probe blob is 1ff1449f. New name, no name re-pointed.
- Checked out in the local lane (detached), `cmake --build build/cmake -j 8`: 39 s; build/cerastes relinked 22:10:35.

## (b) Three new doc examples, local, `--keep-vpr`
Command per run (lane path L): `cd build/m4.5e2/edg/probe52 && $L/build/cerastes verify <file> --std=<c23|c++20> --keep-vpr=<name>`, driven by `flock build/m4.5e2/local-run.lock bash build/m4.5e2/edg/run50.sh <L> build/m4.5e2/edg/probe52 build/m4.5e2/edg/probe52k build/m4.5e2/edg/probe52-out` (8 parallel; 22 s wall; uptime before: load 1.17, 2.13, 5.68). Sources copied unedited to probe52/. Per-run times in probe52-out/*.txt are LOCAL times measured while 8 ran in parallel (7 to 18 s), not isolated.

| file | mode | registered | printed | verdict |
|---|---|---|---|---|
| element_atom.c | c23 | verified, native-ok | verified (3 functions) rc=0 | MATCH |
| element_atom.c | c++20 | same | same | MATCH |
| range_offset.c | c23 | verified, native-ok | verified (2 functions) rc=0 | MATCH |
| range_offset.c | c++20 | same | same | MATCH |
| range_offset_error.c | c23 | error permission @ L20 | one error, line 20 (below) rc=1 | MATCH |
| range_offset_error.c | c++20 | same | same | MATCH |

range_offset_error.c prints exactly ONE row, in both modes:
`.../probe52/range_offset_error.c:20: error: permission: calls `set_two`, which needs to own `q[0..m)`, without owning it`
(The call is `set_two(q, m);` on line 20; the callee requires `owns_range(p + 1, n)`; the caller holds `q[0..m)` and lends n = m.)

Note for the orchestrator (message accuracy only; the verdict and line are right): the place spelling `q[0..m)` drops the callee's offset. The callee's atom is the range from element 1 (`q[1..m+1)`), the text says `q[0..m)`. Same in (c)'s neg_k file below. I did not read the encoder code for why; fail closed either way. Not run: a probe of whether other messages (loop invariants, ensures) have the same spelling.

## (c) Messages of the two third-probe files on e2-edg52p (both modes, identical)
- ptr_spec_range_offset_read_below_wrong.c (registered `error permission @ L14`; MATCH): `.../probe52/ptr_spec_range_offset_read_below_wrong.c:14: error: permission: reads `p[0]` without owning it: the object it points to may have ended` (line 14 is `return p[0];`, the callee owns p[1..1+n)).
- ptr_spec_range_offset_neg_k_wrong.c (registered `error permission @ L21`; MATCH): `.../probe52/ptr_spec_range_offset_neg_k_wrong.c:21: error: permission: calls `at_k`, which needs to own `q[0..2)`, without owning it` (the call is `at_k(q, -1, 2)`: the callee's range would start at q[-1]; the text again shows `q[0..2)`, not `q[-1..1)`).

## (d) Kept Viper
probe52k/ holds 20 files (10 .vpr + 10 .map). The three new examples (12 files) were added to build/m4.5e2/edg/probe51k/ (cp, no overwrite) and appended to its INDEX.md. The two ptr_spec_range_offset_* files' kept Viper (8 files) is byte-identical (cmp) to the copy already in probe51k/ (made on e2-edg51p), so it was not copied again; the INDEX says so.

## (e) Lane
Lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local back at refs/tmp/e2-edg51 (690d204a), rebuilt (build/cerastes relinked 22:12:11), `git status --short` empty. No background job of mine remains. Nothing committed; session worktree untouched (its encode.cpp blob is still a25401c1; I wrote only build/m4.5e2/ files). State file: "LOCAL LANE FREE at e2-edg51".

## Not run
No neutrality proof (not asked); no rerun of the earlier probe sets on e2-edg52p.
