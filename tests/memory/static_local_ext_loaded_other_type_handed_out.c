// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out `int` local `n` the declared-only `get` hands over a `struct obj*` and, through a load, a `struct obj`; a function of another file may keep the address that where gives away and return it as either through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

struct obj** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

int use(void)
{
  struct obj** pp = get();
  (*pp)->k = 1;
  int* q = where();
  *q = 2;
  CERASTES_CHECK((*pp)->k == 1);
  return 0;
}
