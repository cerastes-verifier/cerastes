// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), question 736: another member name keeps two structures without a tag apart, so the handed-out `s` is accepted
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
  CERASTES_CHECK(a->w == 1);
  return 0;
}
