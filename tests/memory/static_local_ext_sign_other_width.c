// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c23, c++20
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out `int` local `n` the declared-only `get` returns an `unsigned long*`; a function of another file may keep the address that where gives away and return it as an `unsigned long*` through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
#include <cerastes.h>
#include <stddef.h>

unsigned long* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  int* q = where();
  *q = 0;
  unsigned long* a = get();
  *a = 1u;
  CERASTES_CHECK(*a == 1u);
  return 0;
}
