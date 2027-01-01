// H09: the address of a local leaves through an out parameter with owns(**out) promised; the caller reads it
#include <cerastes.h>
#include <stddef.h>
void mk(int **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && *out != NULL && cerastes_owns(**out) && **out == 1)
{
  int x = 1;
  *out = &x;
}
int main(void)
{
  int *r = NULL;
  mk(&r);
  return *r - 1;
}
