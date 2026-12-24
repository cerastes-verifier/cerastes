// expect: rejected cerastes-unsupported_declaration @ L17
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out function pointer local `s` the declared-only `lookup` returns a `wide_fn**`; a function of another file may keep the address that where gives away and return it as a `wide_fn**` through a `void *` (`void *p = where(); return p;`), and the typed model takes the two for two objects, so the local is refused at its declaration
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
#include <cerastes.h>
#include <stddef.h>

typedef long wide_fn(int x);
typedef int unop(int x);

extern "C" wide_fn **lookup(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));

unop **where(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r))
{
  static int (*s)(int);  // <- here
  return &s;
}

bool use(void)
{
  wide_fn **p = lookup();
  return *p != nullptr;
}
