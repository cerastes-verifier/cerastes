# edg-backend-A3, report 1: the event and 0036; handover

## Commits (no trailer, nothing pushed)
- Event: **a0ccf7ea1a** on F (on commit 2, 789b19d6a7). Diff `git -C F diff 789b19d6a7 a0ccf7ea1a`; code and docs equal b44db95e4d,
  only tests and recordings changed since.
- 0036: **9e8bb66e3a** on branch 0036 (not merged). Test GH-builtin-memcmp-value fails on upstream (-25, 25, 127 ...) and passes; the
  imported constexpr-string loses exactly eleven static-assertion diagnostics (its 7 default recordings; the edg_x86_32 overrides
  already had -1/1). Owed: its changes+imported suites against 6c9d69db9f.

## What the event is, and what was settled ([read] unless said)
- Line format: `preprocessing event: _Pragma at P, lparen P, string P, rparen P in [...]`; `__pragma`: `lparen P, tokens P to P,
  rparen P`; with FULLY_RESOLVED_MACRO_POSITIONS a token out of an expansion adds ` written at Q`. EDG_PREPROCESSING_EVENTS = 2.
- The chain is collected after the operand: every node made during the scan is in it, the operator's own node is not. [run] e.g.
  `_Pragma(STR(x))` [] -> [STR]; `_Pragma OPEN "..." CLOSE` [] -> [OPEN, CLOSE]; `_Pragma("pack(N)")` shows N (expanded while the
  pragma is read), also inside a system header's macro.
- discard_pp_invocations cannot drop a node in mid-scan: it needs macro_depth == 0 and pp_argument_invocation == 0, and both are
  non-zero for the whole operand; a use of a discarded node is a check_assertion.
- Chain storage: computed in full; an event inside the operand (__COUNTER__) holds the operator's node, which the operator's chain
  leaves out, so no sharing there. Events whose operands expand different macros no longer share storage (bounded by the text of the
  replacement lists; operands in macro arguments are expanded before the rescan and still share).
- The limit of the chain (a separated function-like name) is unchanged and documented.
- Positions: a_source_position holds both: seq/column are the outermost invocation's, orig_seq/orig_column the token's own.
- [run] A pragma operator in an argument used twice: one event per execution. `#if _Pragma(..)`: one event. `#include _Pragma(..)`:
  a front-end error on the pin too. Skipped group: none. Default argument: one event per source scan, not per instantiation.
- Where the front end does not know: a position is null (badly formed operator, empty `__pragma()`).
- **What the event cannot show** (both fail-closed for cerastes only with its position checks): `__pragma` tokens between the first and
  last have no position; an `#ifdef`/`#include` inside an operand is no macro invocation (the string's position shows the file).

## Tests
- Existing GH-pp-events* regexes and recordings rewritten; the one chain change is line 37 of chain{,-c} ([] -> [STR]).
- test-mutator-A2's three tests are now directory tests GH-pp-events-operand{,-c,-ms}/ (the harness copies no header otherwise);
  -ms requires DO_IL_LOWERING (the C++-generating configuration expands the warning pragma's operand and lists a second compile).
  Their -written variants pass on lane build m-evw, listings in S/edg-backend-A3/written-out/.
- [run] changes/GH-pp-events under the harness, both 64-bit configurations: no difference.

## A1 (collected for commit 2)
S/edg-backend-A3/a1.patch, checked on build m-a1. One case not fixable without a mark or an M6 change: the argument of a string
literal operator ("abc"_s) still takes the mark off a plain "abc" (fail-closed; hits "" with <string_view>'s ""sv).

## Not started
Audit M's list (I: bug 0044; II: the amend of commit 2), the merges, the final suites. State file: S/edg-backend-A3-state.md has each
item with its site. No counsel call.
