// expect: error check @ L24
// expect: error check @ L34
// expect: error precondition @ L42
// expect: error invariant-entry @ L52
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_equal.c
// Pins: 0088 items 1a and 1c, one block, off by one, in C's order (a check) and in today's meaning (a requires, an invariant): a pointer is not below an equal one, and the element after another is not below or equal to it
// Pre-registered from record 0088 item 1 (M4.8 session 1, test-mutator-H-4), each function before its first run: one error in each function but below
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
  CERASTES_CHECK(p < q);  // <- here
  (void)!p;
  (void)!q;
}

void next_element(void)
{
  int a[2] = {0, 0};
  int *p = &a[1];
  int *q = &a[0];
  CERASTES_CHECK(p <= q);  // <- here
  (void)!p;
  (void)!q;
}

void at_a_call(void)
{
  int a[2] = {0, 0};
  below(&a[1], &a[1]);  // <- here
}

void walk(void)
{
  int a[2] = {0, 0};
  int *p = &a[1];
  int *q = &a[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(p <= q)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i += 1;
  }
  (void)!p;
  (void)!q;
}
