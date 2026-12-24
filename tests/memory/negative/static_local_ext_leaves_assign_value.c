// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_keeps_helpers.c
// Pins: record 0076 item 19 (question 828): `where` returns the value of an assignment of `&s` to a local pointer (`return p = &s;`), so the address of `s` leaves without a permission and `s` is not handed out, while the program has a declared-only function with an output. Its other file has `get` return the address that `where` gave, so `CERASTES_CHECK(s == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
// Corrected (question 160): `p` is read before `&s` is assigned to it: a pointer only set warns `set_but_not_used`
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
{
  static int s;
  int* g = get();
  s = 3;
  int* p = g;
  *p = 5;
  CERASTES_CHECK(s == 3);
  return p = &s;
}
