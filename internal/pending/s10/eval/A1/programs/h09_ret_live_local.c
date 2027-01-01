// H09: a function promises live(r) for the address of its own local
#include <cerastes.h>
#include <stddef.h>
int *mk(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_live(r))
{
  int x = 1;
  int *q = &x;
  return q;
}
int main(void)
{
  int *r = mk();
  return r == NULL;
}
