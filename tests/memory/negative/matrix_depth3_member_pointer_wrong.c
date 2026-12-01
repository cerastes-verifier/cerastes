// expect: error postcondition @ L28
// expect: error postcondition @ L37
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_pointer.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]): the cell holds three (not four) after the write through p, and four (not five) after the callee's contract; each function fails its postcondition at the return
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]), before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

void bump(struct W* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->m[1][1] == 4)
{
  p->m[1][1] = 4;
}

int elem(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 4)
{
  struct W v[2];
  struct W* p = &v[i];
  p->m[j][l] = 3;
  return p->m[j][l];  // <- here
}

int callee(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 5)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  bump(&v[i]);
  return v[i].m[1][1];  // <- here
}
