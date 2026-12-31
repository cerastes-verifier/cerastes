#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nz(size_t i, const char *a, size_t n) { return !(i < n) || a[i] != 0; }
int k3(const char *s) CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) < 100 && cerastes_forall(nz, s, cerastes_strlen(s)))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nz, s, cerastes_strlen(s))) CERASTES_DECREASES(3 - i)
  while (i < 3) { i = i + 1; }
  CERASTES_CHECK(cerastes_forall(nz, s, cerastes_strlen(s)));
  return 0;
}
int k3b(const char *s, int c) CERASTES_REQUIRES(cerastes_string(s) && (c > 0 || cerastes_forall(nz, s, cerastes_strlen(s)))) { return 0; }
