// expect: error check @ L32
// mode: c23
// c-only: C keeps tags and typedef names apart; in C++ this typedef beside `struct P` is an error
// twin: tests/memory/static_local_ext_tagless_one_tag.c
// Pins: record 0076 item 8 (C), question 736: the declared-only function carries `s`'s atom, so the value stored before its call is unknown after it
#include <cerastes.h>
#include <stddef.h>

struct P
{
  int v;
};

typedef struct { int v; } P;

struct P* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

P* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static P s;
  return &s;
}

int use(void)
{
  P* q = where();
  q->v = 0;
  struct P* a = get();
  a->v = 1;
  CERASTES_CHECK(q->v == 0);  // <- here
  return 0;
}
