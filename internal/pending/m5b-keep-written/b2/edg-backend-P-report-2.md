# edg-backend-P report 2: record 0084 C5 (pragma operators)

**Outcome.** C5 is built: an event is the platform's only when the operator does not stand outside every macro, the
operator's place, every invocation and definition of the chain, **and the `(`, the operand's first and last token and
the `)`** lie in system files (a `__pragma` event is refused outright). Diff: `drafts/c5.diff` (`pp_events.cpp`
only); build `frozen/pp5` (with 2029). `cerastes --selftest` 1497 passed.

- **Lines:** no existing test moves. The operand's positions are the last candidates, and only for an operator inside
  a macro; an operator outside every macro keeps its report at the `#include` with its words. The seven tests named
  by the orchestrator, C23 and C++20, keep their lines (pp4, same code but the new text).
- **Text:** where the operator is a system header's, every definition of the chain is a system file's and the operand
  is not, the refusal now says "takes its operand, in whole or in part, from the program while its operator is a
  system header's, so another compiler may run a pragma that no check of cerastes has seen". The string is in
  `pp_events.cpp`, not `pp_reasons.h`.
- **Drafts (`b1/drafts/commit3`):** the three split tests are reported at L12, their drafted line, the counter operand
  twice at L8. `EventsReaderTests` with `selftest.diff` and the five fixture headers applied to my worktree (then
  removed): 13 OK on pp5. Without the draft tests, `SystemFixtureTests` wants each new header used by a test.
- **The split drafts do not pin C5 by line or tag** (pp1 refuses them too, by the driver): the self-test pins it.
- **System headers:** one C++ program over all libc++ headers and the C headers, and one C program over the C headers:
  the event lists with their verdicts are identical on pp1 and pp4 (3,765 pragma operators accepted in C++, none
  refused; 84,366 lines).
- **Seen on the way:** `_Pragma` operand candidates change nothing for a program that invokes a system macro that
  ends in `_Pragma`: the scan's gate refuses it earlier ("its expansion uses _Pragma or __COUNTER__").

## Proof, both parts
- `cmp2` (pp0 = HEAD against pp5): the 247 test and doc files that name `_Pragma`, `__COUNTER__`, a system fixture or
  one of the two categories, all modes: 460 runs. One file differs, in both modes, in the message only:
  `tests/memory/negative/system_pragma_macro_tail.c` (the driver's "does not stand with its whole operand" is now the
  event gate's text, same line 18, same category).
- `cmp3`: every `rejected` test of tests/annotations, tests/scalar and every `.cpp` elsewhere, C++ modes: 1,573 runs,
  no difference.
- **Not run:** the whole regeneration and every refusal text (the baseline is made on the merged tree), run_tests.py,
  the whole self-test suite of scripts/.

Counsel calls: none. My worktree `S/pp` has both parts; no test or script of it is changed.
