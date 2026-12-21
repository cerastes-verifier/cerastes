#include <cerastes.h>
#include <stddef.h>
const char *id(const char *p)
    CERASTES_REQUIRES(cerastes_string(p))
    CERASTES_ENSURES(r, cerastes_string(p) && p <= r);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *q = id(NULL);
  (void)q;
  return 1;
}
