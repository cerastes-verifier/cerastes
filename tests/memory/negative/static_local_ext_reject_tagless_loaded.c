// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8), question 736: the `B` atom of the declared-only function is reached through a load (`owns(**r)`), so `*r` may hold `&s` and no cover can say so
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } A;
typedef struct { int v; } B;

B** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

A* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static A s;  // <- here
  return &s;
}

int use(void)
{
  B** pp = get();
  B* a = *pp;
  a->v = 1;
  A* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
