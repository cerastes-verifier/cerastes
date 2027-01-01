// H03: array compound literal in an if's substatement
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int c = 1;
  if (c)
    p = (int[]){7, 8, 9};
  return p[1] - 8;
}
