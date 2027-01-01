// H03 twin: braces: must fail
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int c = 1;
  if (c) {
    p = &(int){7};
  }
  return *p - 7;
}
