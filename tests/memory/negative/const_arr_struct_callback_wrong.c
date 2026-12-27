// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_callback.c
// Pins: a callback member claimed to be the other function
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

int main(void)
{
  CERASTES_CHECK(T[1].f == up);  // <- here
  return T[0].f(1);
}
