// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): no header of the program at all: an unnamed parameter of a definition has no position, and its function type passes this file's own structure by value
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
  CERASTES_CHECK(one == 1 && two == 2);
  return 0;
}
