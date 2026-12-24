// expect: rejected cerastes-unsupported_declaration @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_address_arg_internal.c
// Pins: record 0076 item 19 (question 828), case (2): a `static` local that only `main` reaches, so that no declared-only function carries its atom, whose address is passed to the declared-only `keep` under `live`, beside the declared-only `get` with an output. The other file has `keep` store the pointer and `get` return it (and an `atexit` handler that reads it), so `CERASTES_CHECK(s == 3)` verified where `s` is 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void keep(int* p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));

static void f(void)
{
  static int s;
  keep(&s);
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
}

int main(void)
{
  f();
  return 0;
}
