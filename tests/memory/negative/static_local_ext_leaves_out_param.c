// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/static_local_ext_stays.c
// Pins: record 0076 item 19 (question 828): `where` stores `&s` through an out-parameter, so the address of `s` leaves without a permission and `s` is not handed out, while the program has a declared-only function with an output. Its other file keeps the stored pointer and has `get` return it, so `CERASTES_CHECK(s == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void where(int** out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out))
{
  static int s;
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
  *out = &s;
}
