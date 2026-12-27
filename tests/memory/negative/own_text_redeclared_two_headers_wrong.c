// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/own_text_redeclared_two_headers.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): off by one over the header's `x <= 100`
#include "../headers/own_text_redeclared_two_headers_a.h"
#include "../headers/own_text_redeclared_two_headers_b.h"

int own_text_pair[2];

int twice(int x)
{
  return x + x;
}

int main(void)
{
  own_text_pair[1] = 3;
  [[maybe_unused]] int got = twice(101);  // <- here
  CERASTES_CHECK(got == 6);
  return 0;
}
