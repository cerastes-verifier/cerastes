// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): two headers declare one function with the same type, the second without a contract and with other names: they agree
#include "headers/own_text_redeclared_two_headers_a.h"
#include "headers/own_text_redeclared_two_headers_b.h"

int own_text_pair[2];

int twice(int x)
{
  return x + x;
}

int main(void)
{
  own_text_pair[1] = 3;
  [[maybe_unused]] int got = twice(3);
  CERASTES_CHECK(got == 6);
  return 0;
}
