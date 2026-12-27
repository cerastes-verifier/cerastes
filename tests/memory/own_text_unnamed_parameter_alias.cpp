// expect: verified
// expect: native-ok
// mode: c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the same in C++ with an alias declaration and a class type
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
  CERASTES_CHECK(one == 1);
  return 0;
}
