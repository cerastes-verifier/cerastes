#include <cerastes.h>

struct item {
  int count;
  int id;
};

void look(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
}

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct item s = {1, 2};
  look(&s);
  return s.id;
}
