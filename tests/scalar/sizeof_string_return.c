// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 8 (S15, question 1532; was `negative/reject_sizeof_string.c`): `sizeof` of a string literal is its size with the terminator
#include <cerastes.h>

int three_or_four(void)
{
  return (int)sizeof("abc");
}
