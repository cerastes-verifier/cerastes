#include <cerastes.h>
#include <stddef.h>
void f(int **out, int x)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && *out != NULL)
{
  *out = &x;
}
int main(void)
{
  int *c = NULL;
  f(&c, 1);
  int *d = c;
  return d == NULL;
}
