#include "t.h"
void use(setter_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  struct s x = {0};
  f(&x);
  CERASTES_CHECK(x.cb == inc);
}
