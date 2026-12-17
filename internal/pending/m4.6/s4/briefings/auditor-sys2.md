# Soundness re-read SYS2: question 628's refusal as ported onto Commit 4, scoped, 30 minutes

You are the soundness-auditor of cerastes M4.6 session 4 (a fresh instance). You read and probe; you never edit any
repository file, and you never call the advisor. **Write your full report to `build/m4.6/s4/auditor-sys2/report.md`**
(scratch only under `build/m4.6/s4/auditor-sys2/`), and hand back only the verdict line (PASS, or BLOCKING with the
count), the blocking list and the report's path. Read `build/m4.6/s4/briefings/common.md` (rules 1, 3, 7-9 apply to
you). Machine share: 2 verifier runs; no-Silicon probes through the regeneration hook
(`--cerastes_verify_selftest=silicon_timeout`) are enough; every Silicon run under `setsid` or GNU `timeout`, and after
any run `ps -u $(id -u) -o pid,pgid,args | grep -E "z3|silicon"`, killing leftovers by process group.

**What was audited before.** Audit SYS (one full round, PASS, nothing blocking) read the rule as built in a side
worktree on the tree before V2's last fixes: `internal/pending/m4.6/s4/auditor-sys-report.md`. Its should-fix items
were all taken at the port. The rule's record text: `build/m4.6/s4/drafts/0011-item4-628.md` (it lands in decision 0011
item 4 with the commit). The design: `internal/pending/m4.6/s4/part-sys-encoder.md`.

**What is new and is yours to read** (the worktree `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`,
uncommitted on top of `HEAD`, which is Commit 4; nobody edits `src/` during your round; `$W/build/cerastes` is the
ported binary, cmp-equal to `$W/build/m4.6/s4/frozen/sys/`):
1. `git -C $W diff HEAD -- src` against the audited patch `$W/build/m4.6/s4/sys.patch`: the port must be the patch
   plus exactly (a) Audit SYS SF3: the message of `program_file_read_as_system` also names a file marked by
   `#pragma GCC system_header`; (b) SF4: `system_read.cpp` follows `primary->next`, and a second top-level record is
   `internal_inconsistency`; (c) a comment in `encode.cpp`'s `byte_param_in_type` (comment only). Anything else in the
   diff is a finding.
2. SF4's code: is the walk still positive identification (every record shape it does not name is an internal error,
   never silently skipped)? Can a second top-level record arise from a program a user can write (a forced include, a
   `-include` option the driver passes, a command-line macro file), and if so is the run refused rather than ended
   wrongly?
3. The interaction with V2 (Commit 4, record 0075 item 15): a vlibc source file (canonical path under `<vlibc>/src`)
   is exempt by path. Can a program's own text get that exemption through the route this rule refuses (a file of
   the program's reached as a system file whose path is made to look like vlibc's), now that V2's path rule is in the
   same binary? Probe with the V2 fixture option `--cerastes_verify_selftest=vlibc_source_fixture` only where it
   applies (it reads only `tests/vlibc/negative`).
4. The builder's port report `$W/build/m4.6/s4/edg-backend-port-report-2.md`: spot-check one claim of each kind
   (regeneration identical, a probe's output).

**Blocking** is exactly: a program file read with the front end's system relaxations that reaches the encoder
unrefused by a route a program can write, a program's text admitted into an exempt class, or a wrong program that
verifies. A message, position or test gap is a should-fix. Stop at 30 minutes and say what you did not read.
