#include <cerastes.h>
int same(const char *a = "abc", const char *b = "abc")
    CERASTES_REQUIRES(a == b)
    CERASTES_ENSURES(r, r == 1);
int f()
{
  return same();
}
