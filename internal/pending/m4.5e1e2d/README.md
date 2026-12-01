# Pending: what was saved of the third session of M4.5e1e2's continuation (written 2026-11-30)

The third session of M4.5e1e2's continuation (2026-11-26/27, branch `m4.5e1e2d-arrays-of-structures`) kept its
agent reports, audit reports, briefings and probe copies in `.claude/worktrees/m4.5e1e2d/build/m4.5e1e2d/`, and
its handoff asked that the directory stay until the next session had copied it. On 2026-11-30 the worktree and
that directory were gone. Nothing in this directory was run or re-derived on 2026-11-30: it is what could be
read back, and where it came from is said for each file.

## `depth3-drafts/`: six test drafts for three dimensions

Three positives and their three error twins, as a test-mutator of the third session wrote them for
`tests/memory/` and `tests/memory/negative/` **before any lowering for three dimensions existed. They have never
been run.** They were found untracked in the main checkout's `tests/memory/` on 2026-11-30 and moved here
unchanged, with `.txt` appended so that no tool reads them as tests (the form `internal/pending/m4.5e1e2c/`
uses). Their names in the tree are the names here without `.txt`; the twins belong under `negative/`. Each
header says "Pre-registered from record 0064 ... before any run".

## `recovered/`: the reports the next steps rest on

Read back from the session's transcripts (`~/.claude/projects/-Users-mattborland-Documents-cerastes-cerastes/`,
session `5906ab7b-15c3-4349-a714-1eb6ac7f87d6`, its main transcript and the transcripts of its agents). A file
without "handback" in its name is the text a later `Read` of the report returned (the last full read found in
any transcript), with the line numbers stripped; it can differ from the file's final state if the report was
edited after that read. A file with "handback" in its name is the agent's final message as the orchestrator
received it, with the harness's wrapper lines left in.

| File | What it holds | Source |
|---|---|---|
| `il-analyst-report-7.md` | **the first step of the three-dimension lowering** (section "4c": the trusted allocation `alloc_arr_mat_<t>_<R>_<C>` with its `zero_arr_mat_…`, and the walkers that read one inner level) | a full read |
| `il-analyst-report-10.md` | the fix of the third internal error and **the table of every site that can raise the row-of-a-matrix internal errors**, by reading (handoff §3: its group of 14 sites rests on question 348's rejections) | a full read by auditor S5 |
| `edg-backend-report-18-lines-37-116.md` | **"4b: THE ENCODER'S STATEMENTS"** for a whole copy (lines 37 to 116 of that report; the rest was not found) | the output of a `sed -n 37,116p` in an agent's transcript |
| `auditor-report-E1.md`, `-E2a.md`, `-E3a.md`, `-S4.md` | the audit reports of those rounds | full reads |
| `auditor-report-E3b-handback.md`, `auditor-report-S5-handback.md` | the audit reports of rounds E3b and S5 (**S5's finding 1 is the text pin of `split_candidates`' candidate that handoff §3 names as the first item of the three-dimension step**; the handoff calls it "finding 5") | hand-backs |

## What else exists, uncommitted

`build/m4.5e1e2d-recovered/` in the main checkout (ignored by git; it goes when that directory is cleaned):
- the 30 files the agents wrote with the Write tool, replayed with their later edits (`RECOVERY-LOG.txt`);
- 150 files written by shell here-documents (`heredocs/`, `HEREDOC-LOG.txt`): reports, briefings, proof scripts;
- 74 files as later reads returned them (`read-results/`, `READ-RESULTS-INDEX.txt`), 31 of them reports;
- the 42 hand-backs of the main transcript (`handbacks/`, `HANDBACK-INDEX.txt`);
- the auditors' probe sources, copied from the box's `audit` lane (`~/cerastes-e1e2/audit/build/audit-{E1,E2a,E3a,E3b,S4,S5}`):
  `audit-probes/probes.tgz` (5,989 files; the archive is byte-identical to the one made on the box; extract it
  with Python's `tarfile`, since macOS `tar` stops after 3,986 entries) and its extraction beside it.

**Not recovered as files** (they appear in no Write, here-document or read; a hand-back of the agent's turn
may still hold their substance): `il-analyst-report-8.md` and `-9.md`; `edg-backend-report-1.md`, `-10.md`,
`-13.md`, `-16.md`, `-19.md`, `-20.md` and all of `-18.md` but its lines 37 to 116; `test-mutator-report-10.md`,
`-11.md`, `-12.md`, `-18.md` and `-23.md`; `auditor-report-E3b.md` and `-S5.md` other than as hand-backs. Also
not recovered: whatever the agents' scratch directories held beyond the files written by here-document
(`tm*/`, `e2e-probes/`). The box lanes still hold every build, regeneration and rejection list the
session made there (`~/cerastes-e1e2/{base,il,edg,work,audit}/build/e1e2d-*`), and the snapshot refs
`refs/tmp/il*` are in the repository.
