// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function that holds `owns(gs)` or `owns(gs.stock)` of a global structure with such a member array writes a `count`, and `main` keeps every `id`
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct shelf {
  int n;
  struct item stock[2];
};

static struct shelf gs = {2, {{1, 2}, {3, 4}}};

static void shelf(void)
    CERASTES_REQUIRES(cerastes_owns(gs) && gs.stock[1].id == 3 && gs.stock[0].id == 1)
    CERASTES_ENSURES(cerastes_owns(gs) && gs.stock[1].id == 3 && gs.stock[0].id == 1)
{
  gs.stock[1].count = 5;
}

static void member(void)
    CERASTES_REQUIRES(cerastes_owns(gs.stock) && gs.stock[0].id == 1 && gs.stock[1].id == 3)
    CERASTES_ENSURES(cerastes_owns(gs.stock) && gs.stock[0].id == 1 && gs.stock[1].id == 3)
{
  gs.stock[0].count = 5;
}

int main(void)
{
  shelf();
  member();
  CERASTES_CHECK(gs.stock[0].id == 1 && gs.stock[1].id == 3);
  return (gs.stock[0].id == 1 && gs.stock[1].id == 3) ? 0 : 1;
}
