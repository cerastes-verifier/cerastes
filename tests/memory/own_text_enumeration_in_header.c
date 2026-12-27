// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header defines the enumeration and both sides use it, by value and behind a pointer: its range is the same in every file
#include "headers/own_text_enumeration_in_header.h"

int mode_code(enum e v)
{
  [[maybe_unused]] int k = 0;
  switch (v)
  {
    case A:
      k = 1;
      break;
    case B:
      k = 2;
      break;
  }
  CERASTES_CHECK(k != 0);
  return v == A ? 1 : 2;
}

void mode_set(enum e *p)
{
  *p = B;
}

int main(void)
{
  enum e v = A;
  mode_set(&v);
  [[maybe_unused]] int got = mode_code(v);
  CERASTES_CHECK(got == 2);
  return 0;
}
