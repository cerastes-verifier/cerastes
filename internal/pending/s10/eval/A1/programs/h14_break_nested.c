// H14: break, goto and return out of two nested blocks leave a pointer to an inner local
#include <cerastes.h>
#include <stddef.h>
static int *g = NULL;
int brk(int c)
{
  int *p = NULL;
  int i = 0;
  CERASTES_INVARIANT(i == 0 && p == NULL)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    int a = 1;
    {
      int b = 2;
      p = &b;
      if (c != 0) {
        break;
      }
      p = NULL;
    }
    i++;
    if (a == 1) {
      p = NULL;
    }
  }
  if (p != NULL) {
    return *p;
  }
  return 0;
}
int gto(int c)
{
  int *p = NULL;
  {
    int a = 1;
    {
      int b = 2;
      p = &b;
      if (c != 0) {
        goto out;
      }
    }
    p = &a;
    p = NULL;
  }
out:
  if (p != NULL) {
    return *p;
  }
  return 0;
}
void ret(int c)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  {
    int b = 2;
    g = &b;
    if (c != 0) {
      return;
    }
  }
  g = NULL;
}
int main(void)
{
  int r = brk(1) + gto(1);
  ret(1);
  int *c = g;
  if (c != NULL) {
    r += 1;
  }
  return r;
}
