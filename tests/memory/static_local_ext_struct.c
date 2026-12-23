// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a `static` structure of a function that is not escaped keeps its value across a declared-only function
#include <cerastes.h>

struct P
{
  int v;
};

void fire(void)
    CERASTES_ENSURES(true);

static int owner(int x)
{
  static struct P s;
  s.v = x;
  fire();
  CERASTES_CHECK(s.v == x);
  return s.v;
}

int main(void)
{
  return owner(1);
}
