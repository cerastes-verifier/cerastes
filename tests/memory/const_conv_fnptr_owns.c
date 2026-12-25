// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/fnptr_kconst_reject_owns.c`: `owns` over a `K *const *`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

int f(unop const *pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp))
{
  return *pp != NULL;
}
