#include <cerastes.h>
struct item { int id; };
static int first(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 1) && p[0].id < 100)
    CERASTES_ENSURES(cerastes_reads_range(p, 1))
{
  return p[0].id;
}
static const struct item cg[1] = {{8}};
int main(void)
{
  return first(cg);
}
