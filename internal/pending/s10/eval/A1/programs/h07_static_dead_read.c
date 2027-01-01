// H07: as h07_static_dead, and the dead object is read
#include <cerastes.h>
#include <stddef.h>
int f(int c)
{
  static int *sp = NULL;
  int x = 1;
  int r = 0;
  if (c != 0 && sp != NULL) {
    r = *sp;
  }
  sp = &x;
  return r;
}
int main(void)
{
  f(0);
  return f(1) - 1;
}
