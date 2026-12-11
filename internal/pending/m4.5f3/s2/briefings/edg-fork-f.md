# edg-fork #2 (a fresh instance), M4.5f3 session 2: Audit F's fixes in the ghost series

Read first: `build/m4.5f3/s2/briefings/common.md` (rules; machine share **1 verifier run locally, EDG builds at `-j 6`
at most locally**); your predecessor's briefing `build/m4.5f3/s2/briefings/edg-fork-s2.md` (the lane's rules: never
push, never rebase or force-push, no Claude trailer, no `cerastes` string in EDG, the clone `~/Documents/compiler`'s own
checkout stays on `219` untouched, nothing under a cerastes worktree's `third_party/`), its state
`build/m4.5f3/s2/edg-fork-state.md` (take it over and keep it) and reports `build/m4.5f3/s2/edg-fork-report-1.md` to
`-3.md` (the series, the suites recipe, the merge, the detector); **Audit F's report**
`build/m4.5f3/s2/auditor-report-2.md` (all of it) and its probes under `build/m4.5f3/s2/audit-f/` (`pN.txt` programs,
`pN/*.out`, `gen/`, `series/`); **record 0074 item 14 as amended today** (`internal/decisions/0074-ghost-sequences-
and-ghost-code.md`: the Audit F paragraph is now the rule text: B1, B2 with S5, B3, S3, and the new (ix), (x), (xi);
B5's handling). Reports continue: `edg-fork-report-4.md`, ...

**State.** `cerastes-ghost` = `a338c80771` (12 commits on the pin `f0ed5525af`) in the fork worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork`; the fork's `cerastes` = `53fc340af0`
(the merge of `a338c80771` into `92cf5497f3`; local, unpushed). Audit F found the series accepting six things
item 14 says are errors or that let ghost code change what real code means (B1 to B6; none reaches `cerastes verify`
today).

**The work, in this order** (each its own commit on `cerastes-ghost`, no rebase, failing on its parent and passing
on itself, tests in C23 and C++20 under `edg::r_ghost` built from the auditor's probes; each **proved three ways**:
under `edgy` (the real harness: session 1's tests were not, and three test-only commits followed), with the front end
alone (`--no_code_gen`, as cerastes runs EDG without lowering: B3 (b) hid there), and through the cerastes front end
built against the series in `.claude/worktrees/m4.5f3-edg` where the shape is in cerastes's subset):
1. **(ix) / B4:** no tag first declared inside spec-only code outside a spec-only function's body (probes `p4/y02`,
   `y04`, `y06`, `p8/h05` to `h07`; keep the refused forms refused and the C behaviour of `y07`).
2. **B1:** a spec-only declaration that resolves to an existing entity (a `using`-declaration at file or namespace
   scope; any redeclaration) is an error, and nothing marks a real entity (`p6/v01`, `v02`, `p5/u01`, `u04`, `p6/v06`).
3. **(x) / B6:** spec-only code inside a `constexpr` or `consteval` function is an error (`p6/c01`, `c03`, `c06`).
4. **(xi) / S1:** a statement expression inside spec-only code is an error (`p5/u09`, `u10`, `u13`, `u14`).
5. **S3:** a linkage specification without braces as the argument is an error (`p1/s08`, `p5/u07`).
6. **B3:** (a) a spec-only routine named by an attribute of real code (`cleanup`: `p3/n51`, `n26`) and (b) a spec-only
   `operator new`/`delete` selected for real code (`p4/o03`, `gen/g3.cpp`) are errors in the front end proper, with
   `--no_code_gen`.
7. **B2 with S5:** the spec-only depth is saved and cleared around every template instantiation and every body
   compiled from inside spec-only code or a registered attribute's argument, so such code is checked as real code
   (`p4/t02`, `t06`, `t08`, `t11`, `t12`, `p7/w10` to `w14`, `gen/g1`); the false refusal `p3/n32`, `p4/t04` goes.
8. **B5 (report its shape and cost BEFORE building it, then wait for the orchestrator):** a set of spec-only overloads
   that real code's lookup finds but overload resolution rejects hides a real function silently (`p8/h01`, `h03`).
   It changes lookup itself; if the fix is not small and contained, say so: the record's fallback narrows (iv) and
   closes it on the cerastes side.

**Then** (after 1 to 7, and 8 if built): `.rto` recordings for the new tests; the two 64-bit suites once at the new
tip on the box (no difference beyond the pin's own: the same 10 and 2 as at `a338c80771`; the box is capped at 24
jobs after 05:00 UTC); report, and STOP: the orchestrator sends Audit F's scoped re-read to an auditor; only after it
is clean, the second merge of `cerastes-ghost` into the fork's `cerastes` (a new merge commit on top of `53fc340af0`)
and its suites (the known 9 and 6). Time: report when steps 1 to 7 are done or at 3 hours, whichever is first; the
row's fallback (the plan's §5) moves the rest to session 3. Keep the state file current; if your context nears 330k
tokens, stop at a commit boundary, write it and hand back. Stop every process and container you start; on the box,
count zombies before and after.
