#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
// question 726, second program: the other unit, which calls poke(where())
struct s { int k; };
struct s* where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void poke(struct s* p) CERASTES_REQUIRES(cerastes_owns(*p));
void call(void)
{
  poke(where());
}
