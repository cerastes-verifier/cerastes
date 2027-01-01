// H03: compound literal in an else substatement
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int c = 0;
  if (c)
    c = 2;
  else
    p = &(int){7};
  return *p - 7;
}
