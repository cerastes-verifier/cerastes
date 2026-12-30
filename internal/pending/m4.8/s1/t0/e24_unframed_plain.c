#include <cerastes.h>
#include <stddef.h>

void use(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && *n <= 4)
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  (void)a;
  (void)n;
}
