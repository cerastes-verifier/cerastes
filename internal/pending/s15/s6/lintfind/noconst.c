#include <cerastes.h>
#include <stddef.h>
struct item {
  int id;
  int count;
};

struct shelf {
  int n;
  struct item stock[2];
};

static struct item g[2] = {{1, 2}, {3, 4}};
static struct shelf gs = {2, {{1, 2}, {3, 4}}};

static void array(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g[1].id == 3)
    CERASTES_ENSURES(cerastes_owns(g) && g[1].id == 3)
{
  g[1].count = 5;
}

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
  array();
  shelf();
  member();
  CERASTES_CHECK(g[1].id == 3 && gs.stock[0].id == 1 && gs.stock[1].id == 3);
  return (g[1].id == 3 && gs.stock[1].id == 3) ? 0 : 1;
}
