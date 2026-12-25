// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, question 841: a header's `extern` variable and function, named in the contracts of functions with and without a body: each file means the same object
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "headers/static_header_extern.h"

int counter;

int inc(int x)
{
  return x > 0 ? 1 : 0;
}

void bump(void)
{
  counter = counter + 1;
}

int main(void)
{
  counter = 0;
  bump();
  CERASTES_CHECK(counter == 1);
  [[maybe_unused]] cb_t c = pick();
  CERASTES_CHECK(c == inc);
  [[maybe_unused]] int *p = where();
  CERASTES_CHECK(p == &counter);
  return 0;
}
