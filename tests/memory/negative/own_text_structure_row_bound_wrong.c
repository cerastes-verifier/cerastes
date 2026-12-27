// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/own_text_structure_row_bound.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): one row more than `m` has: the header's `cerastes_owns_range(p, n)` is not satisfied
#include "../headers/own_text_structure_row_bound.h"

void put(int (*p)[5], int n)
{
  if (n > 0)
  {
    p[0][4] = 1;
  }
}

int main(void)
{
  int m[2][5] = {{0}, {0}};
  put(m, 3);  // <- here
  return 0;
}
