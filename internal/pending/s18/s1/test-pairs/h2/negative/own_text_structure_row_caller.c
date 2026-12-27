// mode: c23
#include "../headers/own_text_structure_row_unsized.h"

void put(int (*p)[5], int n)  // <- here
{
  if (n > 0)
  {
    p[0][4] = 1;
  }
}
