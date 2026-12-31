// expect: error permission @ L72
// mode: c23, c++20
// twin: tests/memory/call_lend_repeated.c
// Pins: record 0086 item 1: the amount is bound from what the caller holds at the call: after `free` it holds nothing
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
  free(p);
  bump(p); // the block is gone
}
