// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_stays.c
// Pins: record 0076 item 19 (question 828): `where` returns the address of an element of a `static` array under no atom, so the address of `s` leaves without a permission and `s` is not handed out, while the program has a declared-only function with an output. Its other file has `get` return the address that `where` gave, so `CERASTES_CHECK(s[1] == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL)
{
  static int s[4];
  int* g = get();
  s[1] = 3;
  *g = 5;
  CERASTES_CHECK(s[1] == 3);
  return &s[1];
}
