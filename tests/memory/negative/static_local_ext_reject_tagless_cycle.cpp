// expect: rejected cerastes-unsupported_declaration @ L32
// mode: c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8), question 736: a structure that points to itself: the member test ends on the pair it is already comparing and counts it as one
#include <cerastes.h>
#include <stddef.h>

namespace n1
{
struct P
{
  P* next;
  int v;
};
}

namespace n2
{
struct P
{
  P* next;
  int v;
};
}

n2::P* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

n1::P* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static n1::P s;  // <- here
  return &s;
}

int use(void)
{
  n2::P* a = get();
  a->v = 1;
  n1::P* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
