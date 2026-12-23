# edg-fork-m, report 1 (2026-12-23 03:41Z): run U done, the merge committed, native build and GH-* comparison read

## Outcome
- **Run U is done and over: started 03:26:40Z, ended 03:38:56Z**, `edgy` exit 0. No `cerastes-edg-m5b-*` container is left [R: docker ps -a].
  Nothing of ours is running on the box; I put nothing more there until you say S16's check has ended (only git and file copies).
- **The merge is committed: `81af5f444b` on `cerastes-m5b`** (parents c7c4769bca, 5f9fcbce53). Two textual conflicts, both resolved
  keeping both sides; no fork rule changed; no question for you. No fix-up commit so far. [R]
- **Native stock build** (clang-21) of the merge: builds, 0 `warning:` lines in the log [R: $S/m/stock.log]. The base build at
  c7c4769bca too ($S/m/base).
- **GH-* comparison, base against merge: identical.** 139 test files, 1976 runs (cpfe and cpfe-cp, every option set and case,
  --no_wrap_diagnostics --no_code_gen): the whole output and the exit status are equal in every run [R: $S/m/cmp-gh.py,
  $S/m/cmp-gh.txt]. So the three mismatches (GH-postfunc-subst-error 10, 11, 14) come to the merge unchanged from c7c4769bca.
  sft2.py itself reports the same failing cases on both builds (its own limits: cpfe-cp "REQUIREMENTS NOT MET" tests, some
  regexes); it needs EXTRA=--no_wrap_diagnostics here (the harness passes it), else the long worktree paths break the regexes
  (720 false failures). Tell lanes R and Q if they use it.
- **Not run:** run M; the cerastes configuration build (Part E's); code generation of the GH tests (the box suite covers it).

## Run U: unmodified upstream 5f9fcbce53, edg_x86_64 and edg_x86_64_cp, 48 jobs
Test files executed per configuration (both the same): changes 1452, regressions 206, imported 40587, edg 3002, cwg 742,
stdlib 20 [R: executed.elist].

| Suite | x64 non-PASS (diff) | x64_cp non-PASS (diff) |
|---|---|---|
| changes | 86 (0) | 97 (0) |
| regressions | 10 (0) | 21 (0) |
| imported | 9059 (3) | 9044 (3) |
| edg | 84 (1) | 266 (1) |
| cwg | 150 (2) | 150 (1) |
| stdlib | 3 (0) | 3 (0) |

Differences from the commit's expectations (upstream's own on this box, the new baseline): the same six tests as on 2026-12-06.
Both configurations: `imported/gnu/cpp/coroutines/pr106188`, `.../torture/pr115905`, `.../torture/lambda-04-templ-parm`
(BADC(COMPILE) -> ...--OUTPUT MISMATCH), `edg/gnats/21769` (BADC -> BADC--OUTPUT MISMATCH), `cwg/cwg2881` (ABORT ->
ABORT--OUTPUT MISMATCH). edg_x86_64 only: `cwg/cwg1835` (PASS--OUTPUT MISMATCH; in _cp that is what is expected).
So 6 in x64, 5 in _cp.

**cmp_run.py agrees with edgy's own +/- lines: 6 and 5, the same tests and statuses** [R: $S/m/runs/U/cmp.txt, run.log].
Adapted first: upstream's e9ab5f8d5f reads inheritance from tests/.edgy/config.json (default_config, inheritance), so
cmp_run.py now builds each configuration's chain from that file of the run's commit (old rule when the file has no
default_config), prints the chain, and pops explicit PASS lines at every level. For the two 64-bit configurations the chain is
what it was. In 32-bit, edg_x86_32_cp now inherits edg_x86_64_cp (matters for session 3's measure).
run.sh needed no change: preset linux-gcc-debug, base bases/docker/dev-env/gcc and the configuration names exist; edg-exec,
edgdocker and the image are unchanged by the 50 commits.

## The merge
Resolutions and the silent-overlap table (20 files): $S/merge-resolutions.md (for Audit M2). In short:
- src/statements.c, compound_statement_full (C modes): upstream's clearing of the unused `__extension__` position and the
  fork's end of a spec-only statement stand one after the other; independent.
- tests/expectations/edg_x86_64_cp/changes.log: both sides' lines.
- Overlaps: functions changed by both sides are only in declarator.c (2), statements.c (2), templates.c
  (full_specialization); no fork check is skipped by a new caller, early return or moved evaluation that I found. That is
  a reading of the hunks, not a proof: Audit M2 should have it.
- For T-U / Part E: upstream's new typeref kinds exist only under CREATE_LEXICAL_TYPEREFS, which should be FALSE in
  cerastes's configuration [I: from host_envir.h and cmake/EdgFrontEnd.cmake; not built].

## The box's state
- At 03:39Z: s16-check up (about 2 h, idle when the window was agreed), others' containers (runner, vlibc-shim, fedora,
  drone/cir CI), load 83 to 104, about 205 GB available, 0 zombies at the start.
- Our lane: ~/cerastes-m5b/edg-suites/ {tree, run.sh, cmp_run.py, shim, runs/U}. **The merge commit is already in `tree` as
  branch cerastes-m5b (81af5f444b)**, so run M starts with
  `run.sh M 81af5f444b 64 <jobs> changes,regressions,imported,edg,cwg,stdlib` (about 12 minutes at 48 jobs).
  Deviation from the briefing: `tree` is a clone from GitHub (org fork, plus upstream main fetched), not from a bundle: the
  bundle copy would have missed the window. The unused bundle is removed.
- Run U's logs are also in $S/m/runs/U/. Run U's per-case outputs stay on the box (tree/tests/runs/2026.12.23-04.27.20) for
  run T's comparison.

## Left in place
- A detached worktree of the clone at $S/m/base-src (c7c4769bca, the base build's source). `git worktree remove` it at the
  session's end.
- Expected for run M: run U's differences, and GH-postfunc-subst-error cases 10, 11 and 14 in edg_x86_64.
