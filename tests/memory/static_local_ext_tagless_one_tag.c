// expect: verified
// expect: native-ok
// mode: c23
// c-only: C keeps tags and typedef names apart; in C++ this typedef beside `struct P` is an error
// Pins: record 0076 item 8 (C), question 736: a structure with the tag `P` and one without a tag named `P` by a typedef stay two types, members alike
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
  struct P* a = get();
  a->v = 1;
  P* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
