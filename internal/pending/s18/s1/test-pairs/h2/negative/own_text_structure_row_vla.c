// mode: c23
#include "../headers/own_text_structure_row_vla.h"

void put(int n, int (*p)[2]);

int main(void)
{
  int m[1][2] = {{0, 0}};
  put(2, m);
  return 0;
}
