// expect: error check @ L17
// mode: c23, c++20
// A function defined in another file may call this file's functions again, so the value of a static local is unknown
// after the call.
// tag::source[]
#include <cerastes.h>

void notify(void)
    CERASTES_ENSURES(true);

int next_event(int id)
{
  static int last = 0;
  last = id;
  notify();
  // notify may call next_event, which changes last
  CERASTES_CHECK(last == id); // <- error
  return last;
}
// end::source[]
