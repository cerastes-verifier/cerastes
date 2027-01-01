// H07: a static local keeps the address of an automatic object of an earlier call and compares it in the next call
#include <cerastes.h>
#include <stddef.h>
int f(int c)
{
  static int *sp = NULL;
  int x = 1;
  int r = 0;
  if (c != 0 && sp != NULL) {
    r = 1;
  }
  sp = &x;
  return r;
}
int main(void)
{
  f(0);
  return f(1) - 1;
}
