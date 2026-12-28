#include <cerastes.h>

struct item {
  int id;
  int count;
};

static struct item g = {1, 2};

static void nothing(void)
{
}

void use_owns(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.count < 100)
    CERASTES_ENSURES(cerastes_owns(g) && g.count == cerastes_old(g.count) + 1)
{
  g.count = g.count + 1;
}

void use_reads(void)
    CERASTES_REQUIRES(cerastes_reads(g.id) && g.id == 1)
    CERASTES_ENSURES(cerastes_reads(g.id) && g.id == 1)
{
}

int main(void)
{
  use_owns();
  use_reads();
  nothing();
  CERASTES_CHECK(g.id == 1);
  return 0;
}
