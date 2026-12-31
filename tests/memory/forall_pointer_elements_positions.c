// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8 as amended by question 2235 (c): a quantifier over pointer elements keeps the positions it had: a top-level conjunct of a loop invariant, and the right of `||` in a contract
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-7), before its first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nn(int i, int *const *b, int n)
{
  return !(0 <= i && i < n) || b[i] != NULL;
}

void use(int *const *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && (c > 0 || cerastes_forall(nn, p, 2)))
    CERASTES_ENSURES(cerastes_reads_range(p, 2))
{
  (void)p;
  (void)c;
}

void caller(void)
{
  int x = 0;
  int *b[2] = {&x, &x};
  use(b, 0);
  (void)b[0];
  (void)x;
}

int kept(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = 0;
  int *b[2] = {&x, &x};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(nn, b, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)b[0];
  (void)x;
  return 0;
}
