// H12: the address of a parameter is kept in a global and compared after the call
#include <cerastes.h>
#include <stddef.h>
static int *g = NULL;
void f(int x)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g != NULL)
{
  g = &x;
}
int main(void)
{
  f(1);
  int *c = g;
  return c == NULL;
}
