# edg-fork-m-2, phase 2: run M, the assembly of the lanes' commits, run T (a fresh instance)

Read first: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/briefings/common.md`; then phase 1's briefing `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/briefings/edg-fork-m-1.md` (the box rules bind you), report `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/edg-fork-m-report-1.md`, state file
`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/edg-fork-m-state.md` (continue it), `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/merge-resolutions.md`; the plan §3 "Lane M" items 3 and 4. Worktree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/../m5b-fork` (branch `cerastes-m5b`; the merge is `81af5f444b`). Reports
`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/edg-fork-m-report-<k>.md` from k = 2.

1. **Run M** (only when I say that the box is ours; about 12 minutes): `run.sh M 81af5f444b 64 <jobs> changes,regressions,imported,edg,cwg,stdlib`. Expected: run U's differences (6 in `edg_x86_64`, 5 in `_cp`) and
   `changes/GH-postfunc-subst-error` cases 10, 11 and 14 in `edg_x86_64`; nothing else. Anything else: find the commit, report, fix nothing before I answer. Write **report 2**.
2. **The assembly** (when I say that Audits R and Q have passed): cherry-pick the commits of `m5b-q` and `m5b-r` that I name onto `cerastes-m5b` in the order I give. No `-x` line, no trailer; author and
   message as they are. After each commit: build (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/tools/edgbuild.sh`, `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/m/stock`), its own tests on its parent there and on itself. A commit that does not apply cleanly is stopped and reported: its lane's agent resolves it.
   Then all `GH-*` tests at the tip against the merge (phase 1's `cmp-gh.py`): every change belongs to a named commit. Write **report 3**.
3. **Run T** at the assembled tip (when I say): expected run U's differences only (the three cases are settled by R1); and, because `cmp_run.py` compares a case's status and not its output, compare the outputs of
   run U's failing cases with run T's. New tests: recorded as the harness wants them (`.rto`, the expectation logs, `REQUIREMENTS NOT MET` lines in `_cp`): if a new test's recording or its line in
   `tests/expectations/edg_x86_64_cp/changes.log` is missing, say so; the lanes make their recordings through you: phase 1's box tree and EDG's `-W` recording mode, only for tests this session adds. Write **report 4**.
Remove `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/m/base-src` (a detached worktree: `git -C $C worktree remove`) when nothing needs it any more.

**Changed at 04:50Z (this wins over the items above).** The order is: the assembly first, on a **trial branch**, because the box is another session's until about 07:00Z.
A. In a new worktree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-asm` (`git -C $C worktree add -b m5b-asm <path> 81af5f444b`): cherry-pick `m5b-q`'s eight commits in order (`19d5ffbaba fe010cf33c 3c2c9532db aaf0debff5 f663999699 190caa2499 aac8da5bc5 2a4dedefe5`). `cerastes-m5b` stays at the merge until run M has passed.
   Build in `$S/m/asm`. The new tests of each commit there, the GH comparison of the tip against the merge (`$S/m/stock`).
B. Then, when I say so (its last commit is being made), `m5b-r`'s commits, with `37a500b974` folded into `5a68cb29c4` (one commit, the first's subject, a sentence of the second's body: it has no test of its own), the others one by one. The two lanes both change `attribute.c`, `class_decl.c`, `ext_intf.rst` and `edg_x86_64_cp/changes.log`:
   nobody has built the combination, so read each automatic merge of those files (`git diff` of the hunk against the lane's own commit), not only the conflicts.
C. At the tip, locally, both lanes' tests (and all GH tests) in the embedding verifier's mode: every `fn` case and every `fp` case with `--clang_version=210108 --no_defer_parse_function_templates --instantiate=used` forced, by Audit M2's scripts (`$S/audit-m2-probes/fnclang2.py`, `fpclang.py`; copy them, set the paths). An accepted `fn` or a refused `fp` is a finding
   (known: `GH-postfunc-gnu` is refused there, one `--strict` option conflict, and `GH-first-decl-clang-body-ok`/`-variadic-ok` are errors with the deferral off).
D. Run M then runs exactly `81af5f444b`, run T the tip; run T's report also counts the GH cases that ran (without `INCLUDE_EDG_TEST_ATTRIBUTES` every one would be skipped).
Report 2 = A to C.
