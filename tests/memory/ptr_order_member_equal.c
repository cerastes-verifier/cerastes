// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 items 1a and 1c, one block: C's order and today's meaning (a positive ordering in a contract or an invariant) compare the offsets, strictly for < (equal addresses are not below each other) and not for <=
// Pre-registered from record 0088 item 1 (M4.8 session 1, test-mutator-H-4), each function before its first run: verifies
#include <cerastes.h>

void below(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p < q)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  (void)p;
  (void)q;
}

void equal_addresses(void)
{
  int a[2] = {0, 0};
  int *p = &a[1];
  int *q = &a[1];
  CERASTES_CHECK(!(p < q));
  CERASTES_CHECK(p <= q);
  (void)!p;
  (void)!q;
}

void next_element(void)
{
  int a[2] = {0, 0};
  int *p = &a[1];
  int *q = &a[0];
  CERASTES_CHECK(!(p <= q));
  CERASTES_CHECK(q <= p);
  (void)!p;
  (void)!q;
}

void at_a_call(void)
{
  int a[2] = {0, 0};
  below(&a[0], &a[1]);
}

void walk(void)
{
  int a[2] = {0, 0};
  int *p = &a[1];
  int *q = &a[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(p <= q)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i += 1;
  }
  (void)!p;
  (void)!q;
}
