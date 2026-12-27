// expect: error out-of-bounds @ L26
// expect: error out-of-bounds @ L32
// expect: error out-of-bounds @ L38
// expect: error out-of-bounds @ L44
// expect: error out-of-bounds @ L50
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: an index out of range at each depth of static arrays: a structure's element and member array, a matrix's two indexes, a pointer array
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int w[2];
};

static const struct P T[2] = {{1, {2, 3}}, {4, {5, 6}}};
static const int M[2][2] = {{1, 2}, {3, 4}};
static int x = 3;
static int *const Q[2] = {&x, &x};

int element(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
{
  return T[i].x;  // <- here
}

int inner(int j)
    CERASTES_REQUIRES(0 <= j && j <= 2)
{
  return T[0].w[j];  // <- here
}

int row(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
{
  return M[i][0];  // <- here
}

int col(int j)
    CERASTES_REQUIRES(0 <= j && j <= 2)
{
  return M[0][j];  // <- here
}

int ptr(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
{
  return Q[i] == &x;  // <- here
}

int main(void)
{
  return 0;
}
