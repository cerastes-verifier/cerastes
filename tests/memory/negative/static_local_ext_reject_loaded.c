// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_loaded_not_handed_out.c
// Pins: record 0076 item 19 (C) (M8): `where` hands `s` out and no output of the declared-only function is listed: the message names the first, `owns(*r)` of type `struct obj*`, which no part of `s` has; the `struct obj` reached through the load (`owns(**r)`), which may be `&where()` itself stored in the other unit's pointer, is not listed either
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

struct obj** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

struct obj* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct obj s;  // <- here
  return &s;
}

int use(void)
{
  struct obj** pp = get();
  (*pp)->k = 1;
  struct obj* q = where();
  q->k = 2;
  CERASTES_CHECK((*pp)->k == 1);
  return 0;
}
