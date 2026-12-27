// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): an enumeration with a fixed base, declared in the header and completed in this file: its range is its base's in every file, so it is no completed type
#include "headers/own_text_enumeration_fixed_base.h"

enum e : int { A = 0, B = 1 };

void mode_take(enum e v)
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
    default:
      k = 3;
      break;
  }
  CERASTES_CHECK(k != 0);
}

void mode_keep(enum e *p)
{
  (void)p;
}

int main(void)
{
  enum e v = B;
  mode_take(v);
  mode_keep(&v);
  return 0;
}
