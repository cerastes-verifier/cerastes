#include <cerastes.h>
#include <stddef.h>
struct S { int a; int b; };
static int *kept;
int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(kept))
    CERASTES_ENSURES(r, r == a && cerastes_owns(*a) && cerastes_owns(kept) && kept == a)
{
  kept = a;
  *a = 7;
  return a;
}
