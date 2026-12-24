// expect: rejected cerastes-unsupported_declaration @ L22
// mode: c23
// c-only: C keeps tags and typedef names apart; in C++ this typedef beside `struct P` is an error
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out local `s` of a structure without a tag the declared-only `get` returns a `struct P*`; a function of another file may keep the address that where gives away and return it as a `struct P*` through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
#include <cerastes.h>
#include <stddef.h>

struct P
{
  int v;
};

typedef struct { int v; } P;

struct P* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

P* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static P s;  // <- here
  return &s;
}

int use(void)
{
  struct P* a = get();
  a->v = 1;
  P* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
