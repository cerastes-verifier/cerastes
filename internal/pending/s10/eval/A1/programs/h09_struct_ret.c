// H09: the address of a local leaves inside a struct result; the caller copies and compares it
#include <cerastes.h>
#include <stddef.h>
struct W { int *p; int k; };
struct W mk(void)
    CERASTES_ENSURES(r, r.p != NULL)
{
  int x = 1;
  struct W w = {&x, 0};
  return w;
}
int main(void)
{
  struct W w = mk();
  int *c = w.p;
  return c == NULL;
}
