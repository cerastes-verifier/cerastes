// expect: rejected cerastes-unsupported_declaration @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_stays.c
// Pins: record 0076 item 19 (question 828): `where` passes `&s` to a call through a function pointer, so the address of `s` leaves without a permission and `s` is not handed out, while the program has a declared-only function with an output. Its other file passes a function that keeps the pointer and has `get` return it, so `CERASTES_CHECK(s == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

typedef void sink_fn(int* p)
    CERASTES_REQUIRES(p != NULL);

void where(sink_fn* k)
    CERASTES_REQUIRES(k != NULL)
{
  static int s;
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
  k(&s);
}
