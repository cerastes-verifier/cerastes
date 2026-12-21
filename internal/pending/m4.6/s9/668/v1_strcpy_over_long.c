#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(char *m, int n)
    CERASTES_REQUIRES(4 <= n && cerastes_owns_range(m, n))
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m, "abc");
  strcpy(m, "abcdefghijklmnop");
}
