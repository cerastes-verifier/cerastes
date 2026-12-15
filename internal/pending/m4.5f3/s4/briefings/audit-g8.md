# Audit G8 (M4.5f3 session 4): the re-read of round 7 of the preprocessor channel (the unchecked paste), 30 to 45 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s4/audit-g8/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s4/auditor-report-1.md` (as well as handing it back). At most 4 verifier runs at a time.
Stop every process you start. Time box: 30 minutes, 45 at most; lead with the verdict.

**Why:** Audit G7 (session 3; `internal/pending/m4.5f3/s3/audits/auditor-report-10.md`, finding 1) made a wrong C++20
program verify through a re-split of an ordinary string literal: an unterminated character literal as the left operand
of a paste the front end does not check (in `a ## b ## c` with `b` an empty argument the front end records no paste
for #1665, `third_party/edg/src/macro.c` 8262-8277, and lexes the joined text again). The orchestrator's probes this
morning (`build/m4.5f3/s4/probes/r7/`, run with `scripts/cerastes-fe.sh -E`) showed that the paste is needed, that `'ab`,
`u8'` and a lone `"` re-split alike, and that a quote formed by an earlier unchecked paste does too (`p3_formed.c`).
The owner's decision (Q-s4-1): refuse `## p ##` (a parameter between two pastes) in own files and reachable macros,
except when both outer operands are identifiers written in the replacement list, plus a second guard (an unterminated
literal token refused); **one fix and one re-read: a NEW route you find is recorded open under Q-s3-8 (M5b's precise
rule), with no eighth round.** Record 0074 item 18, "The unchecked paste (session 4, round 7)", is the rule text.

**What you read** (in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`, detached at the snapshot `refs/tmp/f3-s4-snap-r7`, its `build/` holding the
frozen binaries `build/m4.5f3/s4/frozen/r7/` (sha256 in its `SHA256` file); `. build/env.sh` there):
- `git diff eced8001 refs/tmp/f3-s4-snap-r7 -- src internal/encoding.md` (round 7 alone; `eced8001` itself is a two-line GCC 15 fix in
  `src/vir`, an unreachable `return` after two exhaustive switches: glance at it, one line in your report);
- the implementer's report `build/m4.5f3/s4/edg-backend-r7-report-2.md` (the rule as built, its proofs, its counts; it is being written while you start: read the code and probe first, the report when it exists; its state file `build/m4.5f3/s4/edg-backend-r7-state.md` meanwhile);
- the new and changed tests: `git diff eced8001 refs/tmp/f3-s4-snap-r7 -- tests` (20 files: four re-expected by the owner's Q-s4-1, one
  control, fifteen pins);
- record 0074 item 18's paragraph "The unchecked paste" (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`).

**The questions** (attack each with a program; `scripts/cerastes-fe.sh -E` and `build/cerastes verify` in the audit
worktree; the native compilers to show a wrong verdict):
1. Does the rule do what the record says: every `## p ##` in an own file or a reachable macro refused, the exception
   exactly two identifier outer operands written in the replacement list, the unterminated-literal guard in own files
   and reachable replacement lists? (A program that passes and should not, or a correct program refused beyond the
   record's stated cost.)
2. **The identifier-outer exception:** can two identifier outer operands with an empty middle ever join into text that
   is not one identifier (a UCN, `$`, a pp-number reading, an encoding prefix followed by a literal from somewhere), or
   form a name the fixpoint does not cover?
3. **Any other source of an empty operand section between two pastes**, or any other paste the front end leaves
   unchecked: `__VA_OPT__` forms, `#p` (stringize) next to a paste, `## ##`, an object-like macro, nested macros whose
   arguments are empty after substitution, `%:%:`, the GNU comma paste, a placemarker from an empty `__VA_ARGS__`.
4. **An empty right operand followed by text** (`a ## b c`, `a ## b ## c d` with `c` empty): does anything re-lex there?
5. The proofs: is the "only these rows changed" claim true (the base side was re-run over the 20 files: report 2 says
   how), and are the over-refusals the record names the only ones?

Classify every finding: **(A) the rule as built does not do what record 0074 says** (a defect of this round: it is fixed
before the commit, with a targeted check), or **(B) a new route the rule does not cover** (recorded open, Q-s3-8; give it a
program and say what a later fix would be). Rank by reachability; mark each claim [R] (seen in output you produced or code
you read) or [I] (inferred).

Note on the audit worktree: its `third_party/*` and `build/edg`, `build/tools` are symlinks to the session worktree's; its `build/env.sh` points at its own `build/` binaries (the frozen r7) and its own `include/`. A probe program that is not valid C after expansion gives EDG errors before any cerastes refusal: make probes that parse.
