// H03: a compound literal in an if's substatement that is no compound statement; C23 6.8.4p3: the substatement is a block, the literal ends with it
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int c = 1;
  if (c)
    p = &(int){7};
  return *p - 7;
}
