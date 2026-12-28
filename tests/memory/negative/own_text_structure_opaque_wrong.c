// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/own_text_structure_opaque.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header's postcondition gives 1: the caller's check is off by one
#include <stddef.h>
#include "../headers/own_text_structure_opaque.h"

struct widget {
  int n;
};

struct widget *widget_chain(struct widget *a, struct widget *b)
    CERASTES_REQUIRES(cerastes_live(a) && cerastes_live(b) && a == b)
    CERASTES_ENSURES(cerastes_live(a) && cerastes_live(b))
    CERASTES_ENSURES(r, r == a)
{
  return widget_pick(a, b);
}

int main(void)
{
  struct widget v = {0};
  [[maybe_unused]] int got = widget_check(&v, &v);
  CERASTES_CHECK(got == 2);  // <- here
  [[maybe_unused]] struct widget *p = widget_chain(&v, &v);
  CERASTES_CHECK(p == &v);
  return 0;
}
