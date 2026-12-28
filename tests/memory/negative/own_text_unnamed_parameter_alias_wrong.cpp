// expect: error check @ L33
// mode: c++20
// twin: tests/memory/own_text_unnamed_parameter_alias.cpp
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `by_name(eat, 1)` returns 1: the check is off by one
#include <cerastes.h>

struct s {
  int a;
  int b;
};

using fn = void(s v);

static int by_name(fn *, int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}

static int plain(void (*)(s), int k)
{
  return k;
}

static void eat(s)
{
}

int main()
{
  [[maybe_unused]] int one = by_name(eat, 1);
  (void)plain(eat, 3);
  CERASTES_CHECK(one == 2);  // <- here
  return 0;
}
