// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a `const` array of 16 elements is frozen whole: its first and last elements are read, a callee reads the whole range and another its upper half
// Pre-registered from record 0078 item 2 (Part L) and counsel report 1 (Q1, "Evidence"), before any run of this file
#include <cerastes.h>
#include <stddef.h>

static int last(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && n <= 16)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[n - 1])
{
  return a[n - 1];
}

int use(void)
    CERASTES_ENSURES(r, r == 32)
{
  const int a[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  int whole = last(a, 16);
  int upper = last(a + 8, 8);
  CERASTES_CHECK(a[0] == 1 && a[7] == 8 && a[15] == 16);
  return whole + upper;
}
