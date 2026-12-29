// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function that holds `owns(g)`, the whole-array atom of a global, writes a `count`, and `main` keeps every `id`
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static struct item g[2] = {{1, 2}, {3, 4}};

static void array(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g[1].id == 3)
    CERASTES_ENSURES(cerastes_owns(g) && g[1].id == 3)
{
  g[1].count = 5;
}

int main(void)
{
  array();
  CERASTES_CHECK(g[1].id == 3);
  return g[1].id == 3 ? 0 : 1;
}
