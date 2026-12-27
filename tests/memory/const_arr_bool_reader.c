// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1535; was `negative/const_array_reject_bool.c`): a `static const` array of `bool` is read-only storage, and a function reads its elements
#include <cerastes.h>
#include <stddef.h>
static const bool B[2] = {true, false};

int use(void)
{
  return B[0] + B[1];
}
