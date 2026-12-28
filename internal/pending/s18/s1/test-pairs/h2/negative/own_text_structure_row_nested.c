// mode: c23
#include "../headers/own_text_structure_row_nested.h"

void put(int (*p)[2][3], int n);

int main(void)
{
  int m[1][2][3] = {{{0, 0, 0}, {0, 0, 0}}};
  put(m, 1);
  return 0;
}
