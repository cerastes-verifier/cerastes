// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two ranges of one literal lent in ONE call (p and p + 1 of the first "abc") beside a second equal occurrence q (result of the bodiless two fixed to 0): the two lends together are capped by that occurrence's own group share
// Pre-registered from record 0075 item 10 (i) (Audit C1's k/u6.c) (Part C1), before any run: verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, so each of these must verify or fail with a mapped error, never exit 3)
#include <cerastes.h>
#include <stddef.h>
int two(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && r == 0);

int f(void)
    CERASTES_ENSURES(r, r == 97)
{
  const char *p = "abc";
  const char *q = "abc";
  return two(p, p + 1) + q[0];
}
