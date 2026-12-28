// expect: error check @ L32
// mode: c23, c++20
// twin: tests/annotations/own_text_includes_first.c
// Pins: question 842 (record 0076, "Amended by S18"): the caller's `check` of the header's contract is off by one
#include "../headers/own_text_api.h"

typedef int count_t;
#define OWN_TEXT_SCALE 2

struct pair {
  int a;
  int b;
};

static int doubled(count_t v)
    CERASTES_REQUIRES(0 <= v && v < 100)
    CERASTES_ENSURES(r, r == 2 * v);
static int doubled(count_t v)
{
  return OWN_TEXT_SCALE * v;
}

int cap(void)
{
  return 3;
}

int main(void)
{
  struct pair p = {0, 0};
  p.a = doubled(cap());
  CERASTES_CHECK(p.a == 7);  // <- here
  return p.b;
}
