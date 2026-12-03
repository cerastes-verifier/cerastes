// expect: error out-of-bounds @ L16
// expect: error out-of-bounds @ L25
// expect: error out-of-bounds @ L34
// expect: error out-of-bounds @ L43
// mode: c23, c++20
// twin: tests/memory/ptr_arith_add_param.c
// Pins: 0065 item 2: p + i with i == n + 1 on a parameter that owns n elements is more than one past the end: out-of-bounds (the range's shape gives off + n <= len only); the same for m[i] + j past a row of three, m + i of a row parameter past n and &*(p + i) past n
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

int past_param(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && 0 <= i && i <= n + 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  [[maybe_unused]] int *e = p + i;  // <- here
  return 0;
}

int row_past_end(int m[][3], int n, int i, int j)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 0 <= i && i < n && 0 <= j && j <= 4)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  [[maybe_unused]] int *e = m[i] + j;  // <- here
  return 0;
}

int rows_past_end(int m[][3], int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 0 < n && 0 <= i && i <= n + 1)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  return (*(m + i))[0];  // <- here
}

int addr_of_deref_past_end(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && 0 <= i && i <= n + 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  [[maybe_unused]] int *e = &*(p + i);  // <- here
  return 0;
}
