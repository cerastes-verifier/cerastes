// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8), question 736: member arrays of different counts correspond: a structure of another file with a flexible array member there is compatible with both `A` and `B`
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; int a[2]; } A;
typedef struct { int v; int a[1]; } B;

B* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

A* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static A s;  // <- here
  return &s;
}

int use(void)
{
  B* a = get();
  a->v = 1;
  A* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
