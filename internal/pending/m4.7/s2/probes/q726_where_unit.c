#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
// question 726: the unit that defines where
struct s { int k; };
struct s* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct s v;
  return &v;
}
