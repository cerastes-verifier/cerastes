// expect: error out-of-bounds @ L14
// mode: c23, c++20
// twin: tests/memory/char_array_global.c
// Pins: 0063 item 3: i <= 3 instead of i < 3 lets the read of a three-element signed char global reach the index 3
// Pre-registered from record 0075 item 1 (Part A), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
static signed char gs[3] = {-1, -2, -3};

int get_s(int i)
    CERASTES_REQUIRES(cerastes_reads(gs) && 0 <= i && i <= 3)
    CERASTES_ENSURES(r, cerastes_reads(gs))
{
  return gs[i];  // <- here
}

int main(void)
{
  int a = get_s(0);
  return a - a;
}
