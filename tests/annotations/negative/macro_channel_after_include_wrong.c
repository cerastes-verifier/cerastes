// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/annotations/macro_channel_after_include.c
// Pins: 0011 item 4 (question 624): the positive with ONE seeded fault, the claim the injection of the probe z01 made true (`f` returns 1) while the program's own `lie` really returns 0: with the macro after the include nothing injects a contract, so the postcondition fails at the return of `f`
// Pre-registered from record 0011 item 4's sub-item and part-m-encoder.md section 5 item 15 (question 624), before any run on the fix: `error postcondition` at `return lie(0);`
#include <cerastes.h>
#include <stdio.h>
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)
#undef putchar

int lie(int x)
    CERASTES_ENSURES(r, r == 0)
{
  return x - x;
}

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);  // <- here
}
