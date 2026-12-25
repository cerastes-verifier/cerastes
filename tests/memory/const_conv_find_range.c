// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: the same over a counted range: `find` returns `(int *)(p + i)`, its contract orders the result against the range across `const`, and a caller writes through the result into its own array and another reads it from a frozen one
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

int *find(const int *p, size_t n, int v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && (r == NULL || (p <= r && r < p + n)))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n)
  CERASTES_DECREASES(n - i)
  for (; i < n; i++) {
    if (p[i] == v) {
      return (int *)(p + i);
    }
  }
  return NULL;
}

void write_own(void)
{
  int a[3] = {1, 2, 3};
  int *q = find(a, 3, 2);
  if (q != NULL) {
    *q = 5;
  }
}

int read_frozen(void)
{
  const int a[3] = {1, 2, 3};
  int *q = find(a, 3, 2);
  if (q == NULL) {
    return 0;
  }
  return *q;
}
