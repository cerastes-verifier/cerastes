// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/lit_shared_callers.c
// Pins: the same sum claimed to be one short
// Pre-registered from record 0075 item 9 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int a(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int b(void)
    CERASTES_ENSURES(r, r == 98)
{
  return "abc"[1];
}

int sum(void)
    CERASTES_ENSURES(r, r == 97 + 98 + 96)
{
  int x = a();
  int y = b() + a();
  return x + y;  // <- here
}
