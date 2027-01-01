// H09: as h09_array_cell, the cells are read through
#include <cerastes.h>
#include <stddef.h>
struct W { int *p; int k; };
int main(void)
{
  int *a[2] = {NULL, NULL};
  struct W w = {NULL, 0};
  {
    int x = 1;
    a[1] = &x;
    w.p = &x;
  }
  return *a[1] + *w.p - 2;
}
