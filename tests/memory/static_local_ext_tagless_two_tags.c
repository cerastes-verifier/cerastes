// expect: rejected cerastes-unsupported_declaration @ L24
// mode: c23, c++20
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out `struct P` local `s` the declared-only `get` returns a `struct Q*`; a function of another file may keep the address that where gives away and return it as a `struct Q*` through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
#include <cerastes.h>
#include <stddef.h>

struct P
{
  int v;
};

struct Q
{
  int v;
};

struct Q* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct P* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct P s;  // <- here
  return &s;
}

int use(void)
{
  struct Q* a = get();
  a->v = 1;
  struct P* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
