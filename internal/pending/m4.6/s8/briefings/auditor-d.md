# auditor-d (M4.6 session 8): Audit D, the row's pages and the tutorial chapter "Strings" (30 minutes)

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8`).
You cannot write files: hand back the report (or a scratch file's path), the verdict (PASS / PASS WITH SHOULD-FIX /
BLOCKING) and the blocking list. At most 2 direct `cerastes verify` probes with `$S/frozen/a/cerastes` under `setsid
timeout 300`; no `run_tests.py`. Read in the main worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`.

**What.** Part D of the plan (`.claude/plans/m4-6-chars-and-strings.md` §6): the user pages of record 0075
(`internal/decisions/0075-chars-and-strings.md`, items 2 to 17 with their amendments: the rule text, which wins). The
diff: `$S/audit-d-pages.diff` (`annotations.adoc` "Strings" and the specification functions table; `memory.adoc`
character buffers, "String literals", "`const` arrays", "The program's arguments" and the not-supported list;
`verifying.adoc` "`<string.h>`", its byte-range and macOS paragraphs and the not-supported list; `error-messages.adoc`;
the new `tutorial/strings.adoc`; `tutorial/index.adoc`; `nav.adoc`). The examples the pages include are under
`doc/modules/ROOT/examples/` (each a test; all 25 new ones verified as written: `$S/test-mutator-d2-report-1.md`, with
the exact driver lines the pages quote). The docs build and both `check_doc_examples.py` checks are clean.

**Read for soundness first:** a page must never tell a user that something is verified, accepted or safe when the
record or the code says otherwise (an overclaim is the blocking kind: a user would rely on it). Then: every statement
of what is supported or refused against the record (and, where the record is vague, the code or a probe); the
quoted messages against `$S/test-mutator-d2-report-1.md`; every limit the record lists as "not built" (M8, S15) is
either on a page or covered by a page's list; nothing describes a future feature (decision 0004 item 8); the tutorial's
claims about each example (line numbers "of the whole file" included). Report each finding with the page, the line and
the record text it contradicts.
