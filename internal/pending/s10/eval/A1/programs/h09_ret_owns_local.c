// H09: a function promises owns(*r) for the address of its own local; the caller reads it
#include <cerastes.h>
#include <stddef.h>
int *mk(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1)
{
  int x = 1;
  int *q = &x;
  return q;
}
int main(void)
{
  int *r = mk();
  return *r - 1;
}
