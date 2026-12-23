# M5b, the owner's answers: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). EDG is used through the organization's **fork**,
which adds "registered attributes" (contracts such as `[[cerastes::requires(...)]]`) to the front end. A wrong program reported as
verified is the worst outcome this project has: a refusal of the fork is never weakened, and in doubt the front end gives the error.

**First read `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/briefings/common.md`** (session 1's rules). They hold, with these changes:
- The session directory is `S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b`: your reports (`$S/<role>-report-<k>.md`), your state
  file (`$S/<role>-state.md`), the tools (`$S/tools/`: `edgbuild.sh`, `sft2.py`, `pr.sh`, `edgyrun.py`) and your scratch are there. Session 1's files (`build/m5b/s1`) are read only.
- cerastes's pin and two of its tests do change now, but only by the orchestrator and the test-mutator. You change nothing in the cerastes worktree but files under `$S`.
- The fork's branches: `cerastes` = `cerastes-m5b` = `7ca74c058a` (the tip, pushed); `cerastes-1010` = `76cfd06573` = `main`'s pin `f6ef17b29e` + one commit;
  `cerastes-1010-fntype` = `23c58997bf` = M4.7's pin `0fb5ec0fc8` merged with it. Each lane has its own worktree beside `m5b-fork`; the worktree and the branches of others are not touched.
- M4.7's session is live on this workstation with Silicon runs: at most 2 EDG builds at once over all lanes (the wrapper's locks), at most 3 `cpfe` processes per lane.
- The session began 2026-12-23 14:11Z. Never call the `advisor` tool or agent.
