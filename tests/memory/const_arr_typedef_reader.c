// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1535; was `negative/const_array_reject_typedef.c`): a `const` array reached through a typedef is read-only storage, and a function reads its elements
#include <cerastes.h>
#include <stddef.h>
typedef const int T3[3];
static T3 K = {1, 2, 3};

int use(void)
{
  return K[0] + K[1] + K[2];
}
