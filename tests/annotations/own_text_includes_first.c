// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): includes first, then anything: a typedef, a macro, a structure, functions
#include "headers/own_text_api.h"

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
  CERASTES_CHECK(p.a == 6);
  return p.b;
}
