// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, question 841: a header's enumerator, `static const` scalar and `static const int` array stand for their values
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "headers/static_header_constants.h"

int first(void)
{
  return 1;
}

int main(void)
{
  [[maybe_unused]] int r = measure();
  CERASTES_CHECK(r <= LIMIT);
  return first() - 1;
}
