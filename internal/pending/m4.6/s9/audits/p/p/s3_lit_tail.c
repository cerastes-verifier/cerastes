#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool same(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == (a == b));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  bool s = same("abc" + 1, "bc");
  if (s) {
    return 1;
  }
  return 0;
}
