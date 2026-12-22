#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
// question 726, first program: the other unit (where has no body here)
struct s { int k; };
struct s* where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void use(void)
{
  struct s* a = where();
  struct s* b = where();
  CERASTES_CHECK(a != b);
}
