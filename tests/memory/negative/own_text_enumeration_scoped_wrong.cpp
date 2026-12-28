// expect: error check @ L24
// mode: c++20
// twin: tests/memory/own_text_enumeration_scoped.cpp
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a scoped enumeration's values are those of `int`: the range of the enumerators may not be assumed
#include "../headers/own_text_enumeration_scoped.h"

enum class mode { A = 0, B = 1 };

void mode_take(mode v)
{
  [[maybe_unused]] int k = 0;
  switch (v)
  {
    case mode::A:
      k = 1;
      break;
    case mode::B:
      k = 2;
      break;
    default:
      k = 3;
      break;
  }
  CERASTES_CHECK(k != 3);  // <- here
}

void mode_keep(mode *p)
{
  (void)p;
}

int main()
{
  mode v = mode::B;
  mode_take(v);
  mode_keep(&v);
  return 0;
}
