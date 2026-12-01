// expect: error out-of-bounds @ L19
// expect: error out-of-bounds @ L27
// expect: error out-of-bounds @ L35
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_rw.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 5: each of the three index steps of v[i].m[j][l] is checked against the length of its own block (the array of elements, the member's row count, the row's cell count): one function per index, out-of-bounds at the first access (the element index reads `v[i]`, the second index is `outside v[i].m`, the third `outside m[j]`)
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 5; the words were measured on the end-to-end probes s02a to s02c (the category only is registered), before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int first(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i <= 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
{
  struct W v[2];
  v[i].m[j][l] = 5;  // <- here
  return v[i].m[j][l];
}

int second(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j <= 2 && 0 <= l && l < 2)
{
  struct W v[2];
  v[i].m[j][l] = 5;  // <- here
  return v[i].m[j][l];
}

int third(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l <= 2)
{
  struct W v[2];
  v[i].m[j][l] = 5;  // <- here
  return v[i].m[j][l];
}
