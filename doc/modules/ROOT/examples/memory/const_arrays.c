// expect: verified
// expect: native-ok
// mode: c23, c++20
// A const array is read-only storage: a global table, a local and a static local read at an index, and a global read as a range.
// Derived from tests/memory/const_array_table.c, const_array_local.c, const_array_static_local.c and const_array_range_arg.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 8)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return T[i];
}

int local_sum(void)
    CERASTES_ENSURES(r, r == 6)
{
  const int a[3] = {1, 2, 3};
  return a[0] + a[1] + a[2];
}

int pick(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 10 <= r && r <= 30)
{
  static const int U[3] = {10, 20, 30};
  return U[i];
}

static const char K[4] = {1, 2, 3, 4};

int ends(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int main(void)
{
  int a = ends(K, 4);
  int b = ends(&K[1], 3);
  CERASTES_CHECK(a == 5 && b == 6);
  (void)a;
  (void)b;
  return 0;
}
// end::source[]
