// expect: error function-type:postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_struct_array_init.c
// Pins: S2: a function converted into a cell deep in an automatic array of structures is proved against that cell's contract type
// From Audit R's probes (M4.7 session 5, S2 to S4; re-read R2, S3)
#include <cerastes.h>
#include <stddef.h>

typedef int pos_fn(int x)
    CERASTES_ENSURES(r, r > 0);

static int one(int x)
    CERASTES_ENSURES(r, r > 0)
{
  (void)x;
  return 1;
}

static int zero(int x)
{
  (void)x;
  return 0;
}

struct two { pos_fn *p[2]; };

int main(void)
{
  struct two a[2] = {{{one, one}}, {{one, zero}}};  // <- here
  return a[0].p[0](1);
}
