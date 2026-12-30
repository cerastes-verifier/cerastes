// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 1 (C5): the liveness amount a call lends is a name bound directly before that call: calls in turn, in a loop, two in one expression (the second amount stays written out, question 2231), a call inside another call's argument, and lends of a heap block
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
  *p += 1;
}

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= *p && *p <= 1000)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int add_to(int *p, int v)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 1000 && 0 <= v && v <= 1000)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + v && r == *p)
{
  *p += v;
  return *p;
}

void in_turn(void)
{
  int x = 0;
  bump(&x);
  bump(&x);
  bump(&x);
  CERASTES_CHECK(x == 3);
}

void in_a_loop(void)
{
  int x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && x == i)
  CERASTES_DECREASES(5 - i)
  while (i < 5) {
    bump(&x);
    i = i + 1;
  }
  CERASTES_CHECK(x == 5);
}

void in_one_expression(void)
{
  int x = 7;
  int y = peek(&x) + peek(&x);
  CERASTES_CHECK(y == 14); (void)y;
  int z = add_to(&x, peek(&x));
  CERASTES_CHECK(z == 14 && x == 14); (void)z;
}

void heap_block(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    abort();
  }
  *p = 1;
  bump(p);
  bump(p);
  CERASTES_CHECK(*p == 3);
  free(p);
}
