// H01 twin: the same with a block: must fail
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  {
    int i = 3;
    p = &i;
  }
  return *p - 3;
}
