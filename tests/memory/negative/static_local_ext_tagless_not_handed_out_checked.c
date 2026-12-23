// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 8 (C), question 736: `s` is not what the declared-only function returns, so `keep`'s store to `s` does not change `a->v`
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } A;
typedef struct { int v; } B;

B* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int keep(void)
{
  static A s;
  s.v = 0;
  return s.v;
}

int use(void)
{
  B* a = get();
  a->v = 1;
  keep();
  CERASTES_CHECK(a->v == 0);  // <- here
  return 0;
}
