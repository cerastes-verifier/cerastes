// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `const` array of structures with a callback member, called through an element by name and at a symbolic index
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100);

static int up(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  return x + 1;
}

static int same(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  return x;
}

struct op {
  step_fn *f;
  int k;
};

static const struct op T[2] = {{up, 1}, {same, 2}};

int apply(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  return T[i].f(5);
}

int main(void)
{
  int a = apply(1);
  int b = T[0].f(a >= 0 && a < 100 ? a : 0);
  CERASTES_CHECK(T[0].f == up && T[1].f == same && T[0].k == 1 && T[1].k == 2);
  return b - b;
}
