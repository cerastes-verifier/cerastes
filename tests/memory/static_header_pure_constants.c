// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, question 841: a header's `pure` function over the header's own constants means the same in every file
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "headers/static_header_pure_constants.h"

int main(void)
{
  [[maybe_unused]] int r = measure();
  CERASTES_CHECK(r <= LIMIT);
  return 0;
}
