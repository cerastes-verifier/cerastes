// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_other_name.c
// Pins: record 0076 item 8 (C), question 736: `get`'s result is not `s`, so storing to `s` does not change `a->w`
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } A;
typedef struct { int w; } B;

B* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

A* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static A s;
  return &s;
}

int use(void)
{
  B* a = get();
  a->w = 1;
  A* q = where();
  q->v = 0;
  CERASTES_CHECK(a->w == 0);  // <- here
  return 0;
}
