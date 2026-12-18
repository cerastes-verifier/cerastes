// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a read range lent from "ab" beside two more occurrences of "ab" held in locals (the result of the bodiless rd is fixed to 0 so no overflow is possible): the holder holds three equal-content occurrences and lends one of them: the lent amount is capped by that occurrence's own group share (item 10 (i))
// Pre-registered from record 0075 item 10 (i) (Audit C1's g/v7.c) (Part C1), before any run: verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, so each of these must verify or fail with a mapped error, never exit 3)
#include <cerastes.h>
#include <stddef.h>
int rd(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == 0);

int f(void)
    CERASTES_ENSURES(r, r == 97 + 97)
{
  const char *x = "ab";
  const char *y = "ab";
  return rd("ab") + x[0] + y[0];
}
