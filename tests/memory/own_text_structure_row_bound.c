// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header writes the row's bound itself: the way out of the four row tests
#include "headers/own_text_structure_row_bound.h"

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
  put(m, 2);
  return 0;
}
