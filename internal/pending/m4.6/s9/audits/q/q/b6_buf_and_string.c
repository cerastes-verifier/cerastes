#include <cerastes.h>
#include <stddef.h>

char first(const char *a, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  return a[0];
}

char f(char *buf, int n, const char *s)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(buf, n) && cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_owns_range(buf, n))
{
  char c = "abc"[0];
  (void)c;
  return first(buf, n);
}

int main(void)
{
  return 0;
}
