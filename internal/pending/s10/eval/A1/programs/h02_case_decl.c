// H02: a declaration behind a case label (C23), its address read after the switch
#include <cerastes.h>
int f(int c)
{
  int *p = 0;
  switch (c) {
    default:
      break;
    case 0:
      int x = 5;
      p = &x;
      break;
  }
  if (p != 0) {
    return *p - 5;
  }
  return 0;
}
int main(void)
{
  return f(0);
}
