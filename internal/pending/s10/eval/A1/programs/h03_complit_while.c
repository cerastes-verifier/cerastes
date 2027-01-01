// H03: a compound literal in a loop body that is no compound statement (C23 6.8.5p5)
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int n = 0;
  while (n < 1)
    p = &(int){7}, n++;
  return 0;
}
