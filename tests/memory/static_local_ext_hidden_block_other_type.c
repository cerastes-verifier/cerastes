// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out `long*` local `last` the declared-only `get` returns an `int**`; a function of another file may keep the address that where gives away and return it as an `int**` through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, cerastes_owns(*r) && (*r == NULL || cerastes_owns_block(*r)));

long** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static long* last = NULL;  // <- here
  return &last;
}

int use(void)
{
  int** p = get();
  free(*p);
  *p = NULL;
  return 0;
}
