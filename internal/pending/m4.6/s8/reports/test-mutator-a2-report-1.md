# test-mutator-a2 report 1 (M4.6 session 8, Audit A1's B1 and S1)

**Outcome: B1 fixed and proven; S1 pinned with 5 twins + 5 must-fail tests, all pass in both modes. Runner handed back.**
Time 02:26Z to ~02:42Z.

## B1: scripts/check_vlibc_headers.sh
Changed (one condition + 2 comment lines, lines 54-56): the probe-word loop drops `-D_FORTIFY_SOURCE=*` as well as
`-D__CERASTES__=*`; the comment cites decision 0075 item 14 (session 8 amendment). shellcheck clean [R].
Proof (frozen/a binaries, a fake root `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/test-mutator-a2/root` with the script copy, identical to the working-tree script [R: diff]):
- (i) Linux, real probe: new script exit 0, "11 compilations as non-system files, no diagnostics ... src/alloc_core.c
  src/alloc_glue_posix.c src/string.c"; old (HEAD) script the same (the probe prints no FORTIFY word on Linux) [R].
- (ii) wrapper `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/test-mutator-a2/fake_cerastes.sh` as $CERASTES_VERIFY: the real probe words plus `-D_FORTIFY_SOURCE=0` right after
  `-D__CERASTES__=1` (macOS's order). New script: exit 0, same 11 compilations [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/test-mutator-a2/new.out]. HEAD script
  (`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/test-mutator-a2/root/scripts/check_vlibc_headers_old.sh`): exit 1, "11 of 11 compilations had diagnostics", each with
  "cerastes-fe: error: -D of _FORTIFY_SOURCE is not supported: it is a reserved identifier (a predefined macro, or a name
  the implementation owns), and changing it can silently change what the program or <cerastes.h> means (decisions 0008 item
  2, 0011 item 2)" [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/test-mutator-a2/old.out]. Not run on macOS [I: the wrapper stands in for it].

## S1: the subobject pins (10 new files)
Five cases, each a must-verify twin `tests/vlibc/string_subobject_<case>.c` (fitting call, then a read showing the copy)
and a must-fail `tests/vlibc/negative/string_subobject_<case>.c` (same program, over-size call; `// twin:` to the
positive; one `error permission` at the call line). All `mode: c23, c++20` in `.c` files; positives `native-ok`.
| case | over-size call (negative) | fit (twin) | negative's expect |
|---|---|---|---|
| row_strcpy | `strcpy(m[0], "abcdefg")`, `char m[2][4]` | "abc" | permission @ L13 |
| member_strcpy | `strcpy(s.a, "abcdefg")`, `struct S{char a[4]; char b[4];}` | "abc" | permission @ L19 |
| element_memset | `memset(v[1].a, 0, 4)`, `struct P{int n; char a[3];} v[2]` | 3 | permission @ L19 |
| pointer_param_memset | `memset(s->a, 'x', 5)`, `owns(*s)` | 4 | permission @ L20 |
| pointer_local_memcpy | `char *p = m[0]; memcpy(p, src, 8)` | 4 | permission @ L15 |
Pre-registered (header line) from the auditor's probes over.c, fit.c, over2b.c, fit2b.c before any run of these files; the
expect lines were not changed after any run (no question-160 correction) [R]. Run results:
- Direct `cerastes verify --std=c23|c++20` on frozen/a, each file once per mode, 3 at a time: every positive verified, every
  negative gave exactly one `permission` error at the expected line, in both modes; messages e.g.
  "calls `memset`, which needs to own `v[1].a[0..4)`, without owning it", "`p[0..8)`", "`s->a[0..5)`" [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/test-mutator-a2/out/*].
  Single run 9 to 11 s each, 1.6 to 2.0 GB peak (the machine was loaded: load average ~19).
- Harness: `wrap_run_tests.py /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/frozen/a -j 5` over the 10 files: **44 passed, 0 failed, 0 skipped, native-ok runs: clang
  10, GCC 10; real 2m07.8s** (user 20m59s: the machine was shared) [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/test-mutator-a2/harness-run.log].
- `python3 scripts/run_tests.py --check-headers` (whole tree): 10711 of 10711 headers ok, 0 orphan golden files, 1 skipped;
  over `tests/vlibc`: 301 of 301 ok [R]. `python3 scripts/check_parts.py verify`: a partition for N in 1..9 [R].

## Notes for the orchestrator
- The record's amended paragraph still says "(to be confirmed by the audit of this amendment)" and cites no pin: it can now
  cite these five tests (not my file).
- The negatives keep the twin's read after the failing call (a `CERASTES_CHECK`); it produced no second error [R].
- Not covered by S1 (not in my brief): the auditor's `memset(p + 4, 0, 5)` of `malloc(8)` and `c[1][2]` of `char c[2][3][5]`.
- Files changed: scripts/check_vlibc_headers.sh; the 10 test files above. Scratch: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/test-mutator-a2/ (fake_cerastes.sh, root/, out/,
  one.sh, old.out, new.out, harness-run.log). Runner: no run_tests.py/Silicon/z3 of mine is running; the runner is handed
  back. Nothing committed, staged or stashed.
