// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out `short` enumeration `c` the declared-only `get` returns an `int*`; a function of another file may keep the address that where gives away and return it as an `int*` through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
#include <cerastes.h>
#include <stddef.h>

enum color : short
{
  RED,
  GREEN
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

enum color* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color c;  // <- here
  return &c;
}

int use(void)
{
  int* a = get();
  *a = 1;
  enum color* q = where();
  *q = GREEN;
  CERASTES_CHECK(*a == 1);
  CERASTES_CHECK(*q == GREEN);
  return *a < 0;
}
