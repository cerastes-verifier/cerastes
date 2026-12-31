#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
typedef void give_t(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a));
static void eats(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
{
  *a = 1;
}
void use(give_t *k, int *y)
    CERASTES_REQUIRES(k != NULL && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*y))
{
  k(y);
}
void g(int *y)
    CERASTES_REQUIRES(cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*y))
{
  use(eats, y);
}
