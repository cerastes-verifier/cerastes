// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/own_text_unnamed_parameter.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `by_declarator(eat, 2)` returns 2: the check is off by one
#include <cerastes.h>

struct s {
  int a;
  int b;
};

typedef void fn(struct s v);

static int by_name(fn *, int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}

static int by_declarator(void (*)(struct s), int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}

static int plain(fn *, int k)
{
  return k;
}

static void eat(struct s)
{
}

int main(void)
{
  [[maybe_unused]] int one = by_name(eat, 1);
  [[maybe_unused]] int two = by_declarator(eat, 2);
  (void)plain(eat, 3);
  CERASTES_CHECK(one == 1 && two == 3);  // <- here
  return 0;
}
