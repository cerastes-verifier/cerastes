// expect: rejected cerastes-unsupported_declaration @ L25
// mode: c23, c++20
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out `struct obj` local `s` the declared-only `get` hands over a `struct other*` and, through a load, a `struct other`; a function of another file may keep the address that where gives away and return it as either through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

struct other
{
  long v;
};

struct other** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

struct obj* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct obj s;  // <- here
  return &s;
}

int use(void)
{
  struct other** pp = get();
  (*pp)->v = 1;
  struct obj* q = where();
  q->k = 2;
  CERASTES_CHECK((*pp)->v == 1);
  return 0;
}
