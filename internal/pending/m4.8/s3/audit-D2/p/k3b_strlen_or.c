#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nz(size_t i, const char *a, size_t n) { return !(i < n) || a[i] != 0; }
int k3(const char *s, int c) CERASTES_REQUIRES(cerastes_string(s))
{
  CERASTES_CHECK(c > 0 || cerastes_forall(nz, s, cerastes_strlen(s)));
  return 0;
}
