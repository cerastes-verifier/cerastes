# auditor-a3 (M4.6 session 10): re-read of the c6 fixes after Audit A2, 60 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict (PASS /
PASS WITH SHOULD-FIX / BLOCKING) and the blocking list. **Machine share: 3 verifier runs** (the frozen binaries with
the regeneration hook `--cerastes_verify_selftest=silicon_timeout`, or `cerastes verify`; no `run_tests.py`). Another
session's java/z3 (an m4.7 worktree) run on this machine: they are not yours; leave them. Time box: 60 minutes. A
**re-read scoped to the fixes**: Audit A (`$S/auditor-report-a-1.md`) and Audit A2 (`$S/auditor-report-a2-1.md`, its
probes in `$S/audits/a2/`) came before; their findings are the context.

**What changed since c5** (`$S/edg-backend-667b/c6-vs-snapB.diff`; the build `$S/frozen/c6/`; the audit worktree
`$S/audit-a3` at snapshot `5dd13e4d` (`refs/tmp/m4.6-s10-snapC`), whose `build/` binaries are c6's; the implementer's report `$S/edg-backend-667b-report-2.md`):
- **A2's B1:** the formed-name route's paste GATE reads raw bytes: it opens on `##` or `%:%:` anywhere in a verified
  file's spliced text (comments, literals, skipped groups included) or a command-line body, or when a raw identifier
  run there names a macro whose replacement text reaches a paste (a closure over macro texts by raw runs). The
  PIECES, the targets they form and the reported line still rest on the reader's identifiers (as c3/c5 and the
  direct reads): a piece the reader hides while the gate is open is the reader's class (A2's B2, fixed below).
- **A2's B2 (the owner's answer (a) to question 676):** the shared reader of record 0074 item 18 (the
  `__COUNTER__`/`_Pragma` channel and record 0011 item 4's scan) continues a pp-number with `'` as EDG's lexer does;
  next to `$`, a byte >= 0x80 or a UCN it takes both readings or refuses; `0$'x'` is refused.
- The records: decision 0011 item 4's sub-item and decision 0074 item 18's amendment (session 10).

**Jobs, in order** ([R] program and outcome on c6, or [I]):
1. **The gate:** a listed or tainted name formed while the gate is closed: a paste the raw scan does not see (a `##`
   split by something the splice join does not join, a trigraph `??=??=`, a macro whose text the IL holds differently
   from the file, a predefined macro, `#pragma push_macro`, a reach the raw runs miss).
2. **The reader:** quote, number, `$`, UTF-8, UCN and raw-string shapes in which gcc-16 or clang-21 (`-E`) show a
   listed name or `__COUNTER__` live while c6 does not refuse; A2's `d00`..`d03`, `d01.cpp`, `e00`..`e03` on c6. The
   test-mutator's generated check (`$S/test-mutator-667b-report-3.md`, when it exists) is an input: read, do not redo.
3. A regression of the reader in the `__COUNTER__` channel: read the differential on c6 (`$S/edg-backend-base-report-5.md`
   when it exists): every existing `preprocessor_state_change` verdict unchanged.
4. Anything in the records' new text that is not true of the code.
Report: verdict, blocking items (program and outcome on c6), should-fix items, what you did not check. **If you find
only further reader disagreements that the base shares (older than this session), say so explicitly per item.**
5. **The implementer's own residual** (`$S/edg-backend-667b-report-2.md`, item 5): a command-line body (or a system
   macro's IL text) holding the `0$'` shape is read without the reader's verdict (`pp_macro_definitions` has always
   ignored it), so a piece or a listed name hidden there may escape: probe `-D'X=DROP(0$'"'"'"') __OPTIMIZE__ ...'`
   style bodies with `#if X`; say whether the base shares it (the `__COUNTER__` channel reads command-line bodies too).
