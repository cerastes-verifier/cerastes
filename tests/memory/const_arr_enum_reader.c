// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1535; was `negative/const_array_reject_enum.c`): a `static const` array of an enumeration is read-only storage, and a function reads its elements
#include <cerastes.h>
#include <stddef.h>
enum E { X, Y };
static const enum E T[2] = {X, Y};

int use(void)
{
  return (T[0] == X) + (T[1] == Y);
}
