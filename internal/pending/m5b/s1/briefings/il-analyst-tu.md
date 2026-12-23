# il-analyst, table T-U: what upstream changed for cerastes (read only for now)

Read first: `$S/briefings/common.md` (`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1`). Role `il-analyst`; scratch
`$S/ila/`. You own one repository file for this task: `$W/internal/notes/m5b.md`, a new section "What upstream changed for cerastes" (write it there when it is
complete; keep the other sections as they are; no commit).

**Read:** the plan §3 "T-U"; `$W/internal/notes/m5b.md` F1, F2; `$W/internal/notes/m5.md` lines 106 to 157; `$W/internal/il-inventory.md` as a reference to search
(which IL facts cerastes relies on), not whole.

**The task.** When cerastes's EDG pin moves from `f6ef17b29e` to the merged fork, cerastes meets every upstream commit from `ec2f12cffa` (the
base of the pin) to `edgcpp/main` = `5f9fcbce53`: about 200 commits (`git -C $C log --oneline ec2f12cffa..edgcpp/main`). Read upstream's entries in `src/Changes` and
`src/pending_changes/` over that range and the commits themselves where the entry does not settle it, and class each commit:
- **N**: nothing to cerastes (code generators, Microsoft mode, modules, the C++ library and runtime, tests, tools, documentation). A one-line list by group is enough.
- **A**: changes what the front end accepts or refuses, or how it reads text, in C23 or C++20 (cerastes's two languages; clang emulation mode,
  `--clang_version=210108`, LP64 Linux and macOS).
- **I**: changes the IL or a position (line or column) that cerastes reads: the back end walks the IL (`$W/src/backend/`), errors point at source lines, page
  examples and goldens hold EDG's messages.
For each A and I commit: the construct with a minimal example; what cerastes does with it today as far as you can tell from the code (a refusal by name, a reader,
nothing); and whether **a registered attribute (a contract), a ghost statement (spec-only code) or a spec-only name can stand in or near the construct**: is there
a construct upstream added in which one of the three is now accepted where no fork rule and no cerastes refusal sees it? Start with the expansion statements
(`e88c89dc43` and its follow-ups), then the lambda, `requires`, `constexpr` and attribute-related commits. Such a construct is a finding that may block the
session: put it first in the report. The fork's rules are in `$W/internal/upstream/attribute-registration.md` §5 (§5.15 for spec-only code); the merged
sources will be on the branch `cerastes-m5b` (worktree `F`, being merged now by another agent: read upstream's side by `git -C $C show edgcpp/main:<path>`).
Also name the commits that move an EDG message's text, number or position that a cerastes test, golden or page is likely to hold (grep `$W/tests` and `$W/doc`).
Reading the commits is a lot: batch it (`git log --stat` first, then the diffs of the A and I candidates; skip code generators' files).
**Report 1:** the table and the findings. Later, in a second message, once two cerastes builds exist, you will run probe pairs through `--il_display` and
`--cerastes_walk`; write the probe files now, one per A or I row where a probe would show the change, under `$S/ila/probes/` with a header line that says what
to look for.
