#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void rows_fit(char (*m)[4], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m[0], "abc");
  CERASTES_CHECK(m[0][2] == 'c');
}

void rows_over(char (*m)[4], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m[0], "abcdefg");
}

void rows_memset_over(char (*m)[4], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  memset(m[1], 0, 5);
}
