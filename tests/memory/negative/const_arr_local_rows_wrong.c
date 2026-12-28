// expect: error check @ L21
// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/const_arr_local_rows.c
// Pins: a wrong cell of a frozen matrix, a zero-filled one and one read through a lent row
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int second(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[1])
{
  return p[1];
}

int zero(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  const int m[2][2] = {{n, 2}, {3}};
  CERASTES_CHECK(m[1][1] == 3);  // <- here
  return m[0][0];
}

int row(void)
{
  const int m[2][2] = {{1, 2}, {3, 4}};
  int a = second(m[1]);
  CERASTES_CHECK(a == 3);  // <- here
  return a;
}

int main(void)
{
  return 0;
}
