// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), question 736: nobody hands `s` out, so a corresponding structure without a tag beside it refuses nothing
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
  CERASTES_CHECK(a->v == 1);
  return 0;
}
