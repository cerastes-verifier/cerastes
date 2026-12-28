// expect: error out-of-bounds @ L20
// expect: error out-of-bounds @ L27
// expect: error out-of-bounds @ L34
// mode: c23, c++20
// twin: tests/memory/const_arr_local_rows.c
// Pins: an index out of range in frozen arrays of structures and rows
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int element(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
{
  const struct P t[2] = {{1, 2}, {3, 4}};
  return t[i].x;  // <- here
}

int row(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
{
  const int m[2][2] = {{1, 2}, {3, 4}};
  return m[i][0];  // <- here
}

int col(int j)
    CERASTES_REQUIRES(0 <= j && j <= 2)
{
  const int m[2][2] = {{1, 2}, {3, 4}};
  return m[1][j];  // <- here
}

int main(void)
{
  return 0;
}
