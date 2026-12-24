// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 823): the handed-out local is a structure with one scalar leaf a level down, so it has one address: an output of exactly its type is listed (`Cover::Same`) and the local is accepted; the caller writes the result whether or not it is `s`
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct inner
{
  int x;
};

struct point
{
  struct inner in;
};

struct point* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct point* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct point s;
  return &s;
}

int use(void)
{
  struct point* p = get();
  struct point* q = where();
  q->in.x = 3;
  p->in.x = 5;
  CERASTES_CHECK(p->in.x == 5);
  return 0;
}
