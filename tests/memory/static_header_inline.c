// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, question 841: a `static inline` function with a body names the header's `static`: both are this file's own
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "headers/static_header_inline.h"

int main(void)
{
  counter = 0;
  bump_own();
  CERASTES_CHECK(counter == 1);
  return 0;
}
