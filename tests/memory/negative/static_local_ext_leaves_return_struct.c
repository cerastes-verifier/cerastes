// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_stays.c
// Pins: record 0076 item 19 (question 828): `where` returns `&s` of a `static` structure under no atom, so the address of `s` leaves without a permission and `s` is not handed out, while the program has a declared-only function with an output. Its other file has `get` return the address that `where` gave, so `CERASTES_CHECK(s.a == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct pair
{
  int a;
  int b;
};

struct pair* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct pair* where(void)
    CERASTES_ENSURES(r, r != NULL)
{
  static struct pair s;
  struct pair* g = get();
  s.a = 3;
  g->a = 5;
  CERASTES_CHECK(s.a == 3);
  return &s;
}
