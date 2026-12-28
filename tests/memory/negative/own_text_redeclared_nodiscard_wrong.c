// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/own_text_redeclared_nodiscard.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): up and down again is the start: the check is off by one
#include "../headers/own_text_redeclared_nodiscard.h"

int step_up(int n)
{
  return n + 1;
}

int step_down(int n)
{
  return n - 1;
}

int main(void)
{
  int up = step_up(1);
  [[maybe_unused]] int down = step_down(up);
  CERASTES_CHECK(down == 2);  // <- here
  return 0;
}
