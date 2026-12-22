// expect: verified
// expect: native-ok
// mode: c23, c++20
// The variable at file scope: the contract of notify does not name it, so notify cannot change it.
// tag::source[]
#include <cerastes.h>

static int last = 0;

void notify(void)
    CERASTES_ENSURES(true);

int next_event(int id)
    CERASTES_REQUIRES(cerastes_owns(last))
    CERASTES_ENSURES(cerastes_owns(last))
{
  last = id;
  notify();
  CERASTES_CHECK(last == id);
  return last;
}
// end::source[]
