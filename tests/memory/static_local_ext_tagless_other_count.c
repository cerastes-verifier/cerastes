// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), question 736: another number of members keeps two structures without a tag apart
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } A;
typedef struct { int v; int w; } B;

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
  a->v = 1;
  A* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
