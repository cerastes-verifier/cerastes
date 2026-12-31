// expect: error lifetime @ L25
// mode: c23, c++20
// twin: tests/memory/do_while_pure_read.c
// Pins: record 0086 item 9: the object the pointer points to ended before the invariant: the dropped row is written
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int value_of(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = 0;
  int *p = &x;
  {
    int y = 0;
    p = &y;
    *p = 1;
  }
  CERASTES_INVARIANT(value_of(p) == 1)
  do {
  } while (0);
  return x - 1;
}
