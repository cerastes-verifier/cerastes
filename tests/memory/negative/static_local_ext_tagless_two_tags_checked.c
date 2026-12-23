// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_two_tags.c
// Pins: record 0076 item 8 (C), question 736: `get`'s result is not `s`, so storing to `s` does not change `a->v`
#include <cerastes.h>
#include <stddef.h>

struct P
{
  int v;
};

struct Q
{
  int v;
};

struct Q* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct P* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct P s;
  return &s;
}

int use(void)
{
  struct Q* a = get();
  a->v = 1;
  struct P* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 0);  // <- here
  return 0;
}
