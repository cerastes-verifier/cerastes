// expect: verified
// expect: native-ok
// mode: c23
// c-only: a const object without an initializer is an error in C++ (#257)
// Pins: record 0078 item 7 (S15, question 1535; was `negative/const_array_reject_no_initializer.c`): a `static const` array without an initializer holds zeros, and a function reads its elements
#include <cerastes.h>
#include <stddef.h>
static const int Z[3];

int use(void)
{
  return Z[0] + Z[1] + Z[2];
}
