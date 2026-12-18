// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a local const int array handed to a reads_range parameter (last: one read, no sum of unconstrained ints) and a const char local to a string parameter: ordinary local arrays, the existing lend
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

int last(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[n - 1])
{
  return p[n - 1];
}

int main(void)
{
  const int a[4] = {1, 2, 3, 4};
  const char s[] = "abc";
  int e = last(a, 4);
  size_t n = my_strlen(s);
  CERASTES_CHECK(e == 4 && n == 3);
  (void)e;
  (void)n;
  return 0;
}
