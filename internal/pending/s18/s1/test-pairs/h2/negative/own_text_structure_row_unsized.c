// mode: c23
#include "../headers/own_text_structure_row_unsized.h"

void put(int (*p)[2], int n);  // <- here

int main(void)
{
  int m[2][2] = {{0, 0}, {0, 0}};
  put(m, 1);
  return 0;
}
