// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19: an output of exactly the type of the scalar leaves of the handed-out structure, every one of which has that type (question 821), with no array element and no inexact twin of it, so the local is accepted
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct two
{
  long a;
  long b;
};

long* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct two* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;
  return &s;
}

int use(void)
{
  long* p = get();
  struct two* q = where();
  q->b = 3;
  *p = 5;
  CERASTES_CHECK(*p == 5);
  return 0;
}
