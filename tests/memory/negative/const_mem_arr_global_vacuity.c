// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_static.c
// Pins: vacuity behind `program_start` and `owns(g)`
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static struct item g[2] = {{1, 2}, {3, 4}};

static void f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g[0].count = 0;
}

int main(void)
{
  f();
  CERASTES_CHECK(false);  // <- here
  return g[0].count == 0 ? 0 : 1;
}
