// H09: the address of a local leaves through an out parameter; the caller compares it
#include <cerastes.h>
#include <stddef.h>
void mk(int **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && *out != NULL)
{
  int x = 1;
  *out = &x;
}
int main(void)
{
  int *r = NULL;
  mk(&r);
  int *c = r;
  return c == NULL;
}
