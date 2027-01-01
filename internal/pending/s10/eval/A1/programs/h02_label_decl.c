// H02: a declaration behind a label (C23), its address read after the block
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  {
    goto L;
  L:
    int x = 5;
    p = &x;
  }
  return *p - 5;
}
