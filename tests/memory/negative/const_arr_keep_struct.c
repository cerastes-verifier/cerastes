// expect: error permission @ L24
// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: a callee keeps the share of one element's leaf of a static array of structures, in a holder and in a `void` holder
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int holder(void)
{
  keep(&T[1].y);
  return 0;  // <- here
}

void other(void)
{
  keep(&T[0].x);
}  // <- here

int main(void)
{
  return 0;
}
