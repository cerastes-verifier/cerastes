# Soundness audit: M4.6 Commit R (F1, the string-only rewording of homes), scoped read, 30 minutes

You are the soundness-auditor of cerastes M4.6 session 1 (record 0075 "Chars and strings", plan
`.claude/plans/m4-6-chars-and-strings.md`). You read; you never edit, and you never call the advisor. Your report comes
back in your hand-back; the orchestrator saves it to `build/m4.6/s1/auditor-report-1.md`.

**Why this read exists.** The plan reads Commit R "with Audit A". The orchestrator's context was compacted 1 h 30 min
into the session, and the session must close at its first split point (Commit R); Part A moves to session 2. The rule
that the audit of a diff to `src/` comes before its commit still holds, so this is a scoped read of Commit R alone.

**What to read.**
- The snapshot: `git diff b646f329 refs/tmp/m4.6-s1-r` in the worktree
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (the audit worktree
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s1/audit-r` is checked out at that
  snapshot, for reading files whole). 23 files: `src/backend/encode.cpp` (22 lines), 21 test files (one comment line
  each; `own_payload_reject_string.c` two), `doc/modules/ROOT/pages/memory.adoc` (one line).
- The rule (plan §1, "Commit R (F1)"; the "Not built" lists of plan §2's record text): a form this row builds keeps
  "M4.6"; a `const` object, member, compound literal, `&K` of a `const` global, a `static const` scalar, an
  allocation cast to or a `free` of a pointer to `const`, `sizeof("abc")` go to **S15** (`internal/notes/s15.md`); a
  string payload, a compound literal initialized from a string literal and the string forms of M8 go to **M8**.
- The proof (edg-backend report `build/m4.6/s1/edg-backend-report-4.md`, frozen build `build/m4.6/s1/frozen/r/bin/`):
  `rejections.py --base` identical (3937 runs, 6048 lines); `rejtexts.py`: 24 files / 40 lines differ, all reworded
  messages (`build/m4.6/s1/commit-r/rej-diff.txt`); `regen_vpr.py` 10738/10738 byte-identical; VIR self-test 4441 +
  1162 cases, 0 problems, identical; `format.sh --check` clean. The test lines: `run_tests.py --check-headers` 9385/9385.
  (The test line in `own_payload_reject_string.c:5` was changed after that proof; it is a comment.)

**What to decide (in this order, stop when the time box ends and say what you did not read).**
1. No token of code changed: every changed `encode.cpp` line is inside a string literal or a comment; no `// expect:`,
   `// mode:`, `// twin:` line changed in a test; the page change is prose. A changed code token is a blocking item.
2. Nothing a user reads now promises a wrong home in a way that would let a later session build a form unaudited, or
   hide an unsupported form: each new home matches the rule above. Name any line whose home you would set otherwise,
   with the reason (should-fix, not blocking, unless it misstates what is verified today).
3. The edg-backend's open notes: `encode.cpp:15138` "the address of a string literal (M4.6) or of a constant (S15)"
   is the message for `abk_temporary`, which no test reaches (a label only: fail closed either way?); `:24044` and
   `:28253` are texts no test exercises.
4. Anything in the diff that could change a verdict, a Viper program or a position map (the proof says none).

Probes: none are needed; if you run one, use `build/m4.6/s1/frozen/r/bin/` read-only, one run at a time, and nothing
that writes outside `/tmp/claude-*` scratch. Report: blocking items (a wrong program verifies, or a code change), then
should-fix, then notes, each with file:line. Start with one line: PASS, or BLOCKING with the count.
