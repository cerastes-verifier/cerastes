# Audit 5: confirmation of D1 and D2

**Nothing of D1 or D2 is open, and I have no blocking finding left.**

Base: W/build/m5-0-locals/audit5/scripts/mutate.py (sha256 d5d886efa6022810...). The working file changed while I ran (sha256
e4fad3a635e6e155...); the only difference is one condition wrapped over two lines, at line 1966. The self-test file and the README
have not changed.
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/mutate-locals
S = /tmp/claude-1000/s/870702476662/scratchpad/audit1

## (a) Programs

104 programs of reports 1 to 4, with your a.c and b.c.
- **D1:** none has a wrong bucket. I also ran the reader on the names that report 4 left out: UNFOLD, INVARIANT, DECREASES,
  OWNING_N, UNINIT, NOT_INVALIDATING. In S/q/a, b and p the deletion of the `assert` is still bucketed, which is right: `assert` is
  the macro there, so the program only loses a check.
- **D2:** the four spellings (backslash and blank, CR LF, `*\` before `/`, the same with a blank), in .c and .cpp: no bucket.
- **What is still bucketed wrongly** is in programs that `cerastes verify` does not accept: `#define CERASTES_H`, `#define check`,
  `#define uninit`, `#define __assert_fail`/`void`, `#define if`, an escape in a pragma's string, a literal that fits no type.
- The other bucketed mutants in my programs are right (trigraphs and a lone CR included: EDG reads those files as `lex` does).

## (b) The patch

No mistake found. One gap in the tests, no hole: with the file-wide `_Pragma` refusal removed all tests pass, because the one test
(test_mutate.py:3416) puts it directly before the check, where the statement is refused anyway. A `_Pragma` at file scope would pin
it. The `all` over the open brackets (n1) is not pinned either. 5 of my 7 removals fail a test. 392 self-tests pass with
CERASTES_REQUIRE_E2E=1.

## (c) `requires`/`ensures`

As on main: 0 differences over 287,519 mutants in 10,095 files, 0 id differences. The 227 mutants that join and the 2 that leave
are the same ids as in the first gained.json.

## (d) README

Rules 6 and 7 match the code.

## Further shapes

None came to me.

## Not checked

The EDG comparison and the verifier over the whole tree, in any round: that evidence is yours, I read its logs and sampled.
Your first verifier run over the 227 ids still applies, since the set is the same.
