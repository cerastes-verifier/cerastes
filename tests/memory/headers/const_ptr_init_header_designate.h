#include <cerastes.h>
#include <stddef.h>

static const int limit = 4;
extern const int *gp;

int above(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == &limit)  // <- here
    CERASTES_ENSURES(r, cerastes_reads(gp))
{
  return 0;
}
