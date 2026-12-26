// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 4 (S15, the plan's flip; was `negative/static_local_const.c`, 0041 items 2 and 12, question 78): a `static const` scalar local is a named constant of its function, and its uses fold
#include <cerastes.h>

int get(void)
{
  static const int k = 9;
  return k;
}
