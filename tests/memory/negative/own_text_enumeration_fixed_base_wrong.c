// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/own_text_enumeration_fixed_base.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a fixed base's values are its base type's: the range of the enumerators may not be assumed
#include "../headers/own_text_enumeration_fixed_base.h"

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
  CERASTES_CHECK(k != 3);  // <- here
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
