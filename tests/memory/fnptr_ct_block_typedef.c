// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ refuses two function typedefs of one name and function type (question 735)
// Pins: record 0076 item 1: a block-scope typedef that hides a file-scope contract type is the one read: its contract (of the type it names) is proved of the implementer and learned by the call
#include <cerastes.h>
#include <stddef.h>

typedef int pick_fn(void)
    CERASTES_ENSURES(r, r == 1);

typedef int second_pick_fn(void)
    CERASTES_ENSURES(r, r == 2);

int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

int use(void)
{
  typedef second_pick_fn pick_fn;
  pick_fn *p = two;
  int r = p();
  CERASTES_CHECK(r == 2);
  return r;
}
