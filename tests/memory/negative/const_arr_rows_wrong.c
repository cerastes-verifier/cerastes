// expect: error postcondition @ L25
// expect: error postcondition @ L31
// expect: error postcondition @ L37
// expect: error postcondition @ L43
// expect: error check @ L49
// mode: c23, c++20
// twin: tests/memory/const_arr_rows.c
// Pins: a wrong value of a middle, the last and a zero-filled cell of a matrix, and of a cell through a lent row
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const int M[3][2] = {{1, 2}, {3}, {5, 6}};

static int second(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[1])
{
  return p[1];
}

int middle(void)
    CERASTES_ENSURES(r, r == 3)
{
  return M[0][1];  // <- here
}

int last(void)
    CERASTES_ENSURES(r, r == 5)
{
  return M[2][1];  // <- here
}

int zero(void)
    CERASTES_ENSURES(r, r == 3)
{
  return M[1][1];  // <- here
}

int row(void)
    CERASTES_ENSURES(r, r == 5)
{
  return second(M[2]);  // <- here
}

int main(void)
{
  int f = M[1][1];
  CERASTES_CHECK(f == 3);  // <- here
  return f;
}
