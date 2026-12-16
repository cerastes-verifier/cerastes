# Soundness re-read B2: Audit B's fixes in M4.6 Part B's encoder, scoped to the fix's diff, 30 minutes

You are a fresh soundness-auditor of cerastes M4.6 session 2. You read and probe; you never edit any repository file,
and you never call the advisor. Put your full report in your hand-back (the orchestrator saves it to
`build/m4.6/s2/auditor-report-5.md`). Start with one line: PASS, or BLOCKING with the count.

**Context.** Audit B (`build/m4.6/s2/auditor-report-3.md`: should-fix 1, notes 4 and 6) passed Part B (the string atoms,
record 0075 items 3 to 7) with should-fix items. The fixes (`build/m4.6/s2/edg-backend-b3-report-3.md`, with its
appended follow-up): (1) the character type of a string parameter, of `cerastes_strlen`'s operand, of a pointer local's
root and of Part A's string initializer's element is decided on EDG's type through typedefs (`ik_char`,
`ik_signed_char`, `ik_unsigned_char`), no longer by the VIR type's name, which depended on declaration order
(`char8_t` was accepted when `unsigned char` was named first); `string_shape`'s element test now only requires the
VIR element to equal the callee's pointee; (2) item 6 (iv): a pointer local's root holds only when every local in its
initializer chain is never written (`Ctx::str_parent`, `Ctx::str_written`), the local at the call may step; (3) a
refused `cerastes_strlen` no longer leaves an effect mark (`encoded_effects.erase`), so `owning(n)`'s count reports one
refusal, not an internal error; (4) an IL fact in `internal/il-inventory.md`.

**What to read.** `git diff refs/tmp/m4.6-s2-bl1 refs/tmp/m4.6-s2-b2` in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (`src/backend/encode.cpp` +70/-13,
`internal/il-inventory.md`); the audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/audit-b2` at `refs/tmp/m4.6-s2-b2`
(`18196045`), with the frozen b2 binaries in its `build/` (`cerastes` sha256 c82b5b73…) and its own `build/env.sh`.
Audit B's probes are in `/tmp/claude-1000/s/015643771245/scratchpad/audb/p/` (`b5*`, `h1_chain_misroot.c`, `r3_assigned.c`).

**What to decide:** (1) is every character test now order-independent and exactly the three types (typedefs through,
`char8_t`, `wchar_t`, `char16_t`, `char32_t`, `bool`, enumerations refused), and does the weaker `element_ok` in
`string_shape` let any non-character or mismatched element through to a verified call (an array of `signed char`
passed to a `const char *` parameter needs a cast in C: what does a cast make of it?); (2) can a pointer local reach a
call with a root that is not the object it points into, through any write the new tracking misses (an assignment in a
nested block, through `&q`, `*(&q) = ...`, a `for` header, a comma expression, a compound assignment other than the
steps, a write in a callee through a pointer to the local, a `goto` around the initializer) — and if it can, does the
call still only fail (G1), never verify wrongly; (3) does the `encoded_effects.erase` drop a real effect mark that
another path needs (a term with a side effect that is NOT refused)? Probes on the audit worktree's frozen binaries,
at most 2 concurrent verifier runs, through `--cerastes_verify_selftest=silicon_timeout` where acceptance is the
question; write only under your scratch directory; stop every process you start. Report: blocking items (a wrong
program verifies: the program), then should-fix, then notes, with file:line.
