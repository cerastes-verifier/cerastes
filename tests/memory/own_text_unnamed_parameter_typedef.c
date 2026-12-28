// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): with a header of the program: a typedef of this file has an unnamed parameter that takes this file's structure by value; it is this file's, not the header's
#include "headers/own_text_unnamed_parameter_typedef.h"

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
  CERASTES_CHECK(one == 1);
  return 0;
}
