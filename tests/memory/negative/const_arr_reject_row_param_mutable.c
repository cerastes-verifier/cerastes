// expect: rejected incompatible_param @ L20
// mode: c23
// c-only: C++ adds the `const` itself
// twin: tests/memory/const_arr_row_param.c
// Pins: C: a plain mutable matrix for a `const` row parameter is the front end's #167, an error here (C++ accepts it: const_arr_row_param_mutable.cpp)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int sq(const int m[][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(m, n) && 0 < n)
{
  return m[0][0];
}

static int U[2][3] = {{1, 2, 3}, {4, 5, 6}};

int main(void)
{
  return sq(U, 2) - 1;  // <- here
}
