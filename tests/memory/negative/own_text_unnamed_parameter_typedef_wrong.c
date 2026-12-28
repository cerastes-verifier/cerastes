// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/own_text_unnamed_parameter_typedef.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `count(eat, any_id(1))` returns 1: the check is off by one
#include "../headers/own_text_unnamed_parameter_typedef.h"

struct s {
  int a;
  int b;
};

typedef void fn(struct s);

static void eat(struct s)
{
}

static int count(fn *, int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}

int any_id(int x)
{
  return x;
}

int main(void)
{
  [[maybe_unused]] int one = count(eat, any_id(1));
  CERASTES_CHECK(one == 2);  // <- here
  return 0;
}
