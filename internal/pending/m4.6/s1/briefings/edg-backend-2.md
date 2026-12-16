# edg-backend #2, M4.6 session 1: Commit R's encoder lines and Commit R's proof

You replace edg-backend #1 (retired after Step 0 at about 300k tokens of context). Read first:
`build/m4.6/s1/briefings/common.md` (rules for every agent), `build/m4.6/s1/edg-backend-state.md` (your
predecessor's state: what is built, where the baseline is, the P93 scratch), `build/m4.6/s1/edg-backend-report-2.md`
(the baseline's commands) and **`build/m4.6/s1/briefings/commit-r-homes.md`** (the table, the rules, the proof).
Skim the plan's §1 ("Not built") so you know which forms M4.6 builds. Role name for your report and state files:
`edg-backend` (continue the numbering: your reports are `edg-backend-report-4.md`, `-5.md`, …). **Machine share: 1
verifier run**; the proof's tools at `-j 8`.

## 1. Commit R: your lines

Every line of `src/backend/encode.cpp` that names M4.6 (`grep -n 'M4\.6' src/backend/encode.cpp`: 38 at
`b646f329`). For each: keep "M4.6" when the text names a form this row builds, or reword it to its home (S15 or M8)
by the table. **String-only**: no line added or removed, no logic touched, `scripts/format.sh --check` clean
(rewrap only within the same line count; a message string may be split across source lines only if the line count
stays). Decisions already taken for lines the table leaves open:
- `:15138` "the address of a string literal or of a constant (M4.6)": P93 found this site refuses a **global
  pointer initialized from a literal** (`const char *g = "glob"`, `ck_address abk_constant`), which Part C builds
  (item 10). So the text keeps M4.6 for the literal; if the same site also refuses the address of another constant
  (not a literal), name S15 for that part ("the address of a string literal (M4.6) or of a constant (S15)").
- `:16947` `static const`/`static constexpr` local: one message for scalars (S15) and arrays (M4.6, item 11):
  "(a `const` array: M4.6; other `const` objects: S15, …)" keeping the decision citation.
- `:23963` an array compound literal initialized from a string literal: **M8** (not in the plan's §1; the
  orchestrator lists it as a deviation).
- `:24044` an array compound literal used as anything but its decay: M8 (and S15 for a `const` one if the text
  names `const`).
- `:24516` "a `const` array, M4.6" inside an array of structures: S15 (a `const` array of structures).
- `:14019` (a comment: "literal and a compound literal stay as they were (M4.6)"): read the context and apply the
  table (a string literal keeps M4.6; a compound literal: M8, a `const` one S15).
- `:603`, `:630`, `:737`, `:757`, `:31224`, `:31229` (`const` structures), `:39191` (`const` member), `:39317`,
  `:39323` (`const` array member), `:658` (a qualified row parameter), `:15166`, `:24746` (the address of a `const`
  object), `:23918`, `:24111` (`const` compound literals), `:28253`, `:28464` (an allocation cast to / `free` of a
  pointer to `const`): **S15**.
- Keep M4.6: `:188`, `:814`, `:1215`, `:1216`, `:1229`, `:1801`, `:2434`, `:2435`, `:3698`, `:16674`, `:16754`,
  `:16854`, `:28124` (forms Parts A, C and H build).
If a line's subject fits none of these, stop and report it.

## 2. The proof (once your lines are done; the test-mutator's 21 test comment lines and the orchestrator's page line are already in the working tree)

Build (`flock build/m4.6/build.lock cmake --build build/cmake`), then freeze the binaries into
`build/m4.6/s1/frozen/r/` (as `base/bin/` was built, with its `cerastes-fe.sh` wrapper). Then, from the commit-r
homes file's "Proof" paragraph, with the frozen R binaries: `rejections.py` against `base/rejections.txt` (no
difference in tag or line), `rejtexts.py` into `build/m4.6/s1/commit-r/rej-out` and a diff against
`base/rej-out` (every differing file listed with its old and new text: only reworded messages), `regen_vpr.py
--out build/m4.6/s1/commit-r/vpr` and `scripts/vprdiff.py` against `base/vpr` (no difference), the VIR self-test
into `build/m4.6/s1/commit-r/selftest` (same counts, 0 problems), `scripts/format.sh --check`, and the final grep
(`grep -rn 'M4\.6' src/ scripts/ doc/ tests/`: only lines whose form this row builds; list them with the form).
Report as `edg-backend-report-4.md` (outcome first; each command, its exit and counts). Then stop: Part A's
briefing comes when the orchestrator files record 0075.

Do not delete `build/m4.6/s1/p93/` (the orchestrator removes scratch at the close).
