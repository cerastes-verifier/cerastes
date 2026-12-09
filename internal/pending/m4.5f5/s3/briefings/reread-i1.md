# Re-read I1 (M4.5f5 session 3): item 1, a void function called through a function-like macro — 30 minutes, scoped

You are the soundness-auditor (read-only; never edit, write or commit; never call the `advisor` tool). Hand your
report back as text; the orchestrator saves it as `build/m4.5f5/s3/auditor-report-<n>.md`.

**Context.** cerastes is a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). A wrong program reported as
"verified" is the worst outcome. The owner asked (session 2's close) for a small fix outside the current row: in any
program, `void nop(int x) { }  #define NOP(x) nop(x)  ... NOP(1);` was refused with two errors ("the value of a void
call is used" at the `#define`, "an expression of type void that is not a call" at the invocation). The fix: the
reader's expression statement removes the macro's position wrapper around a void call that is the whole expression
statement, and nothing else; every diagnostic of the call points at the invocation line (invariant 7). The owner left
record 0073 item 11's macro forms in M8 (`t->left = ID(t->left);`, `tree_dispose(LEFT(t));`): with the fix, a call
through a macro whose argument item 11 would rewrite (`DISPOSE(t->left);`) must stay refused.

**Scope, narrow.** `git -C AUDIT_WT diff BASE SNAP -- src tests` (both named in your prompt). The edg-backend's
report: `build/m4.5f5/s3/edg-backend-report-2.md` in the main worktree (read it, do not trust it).

**Questions:** (1) does the peel take exactly the macro position wrapper (the IL node kind, its operand a void call,
the whole expression statement) and nothing else: can it peel any other node (a cast to void, a comma, a conditional,
a statement expression, a nested wrapper, a call whose value is used, a non-void call), and can a peeled call reach a
rule it could not reach before with a different meaning (item 11's rewriting; the sequencing of a call beside another
access; a call in a loop's condition or step)? (2) does every diagnostic of the call (refusal, precondition, a row
at the call) point at the invocation, in both modes (c23, c++20)? (3) is the base's behaviour unchanged for every
program without such a call (the regeneration byte-identical, the rejection corpus unchanged: the edg-backend's
proofs; spot-check)? (4) are the new tests a real positive, a real twin (one error, at the invocation, for the
callee's `requires`) and a correct pin?

**Running things:** the frozen binaries in AUDIT_WT/build (`. AUDIT_WT/build/env.sh`); probes from your own
`/tmp/<dir>` or scratchpad with explicit `--keep-vpr` paths; at most 4 verifier runs at once, none while a
`run_tests.py`, `viper_mutate.py` or a whole-regeneration `lint_viper.py` runs (`ps -eo args | awk '$1 ~ /python/ &&
/run_tests.py|viper_mutate.py|lint_viper.py/'` empty). Output: numbered issues with file:line and severity (blocking:
a wrong program can verify / should fix / note), and what you reproduced. Stop every process you start.
