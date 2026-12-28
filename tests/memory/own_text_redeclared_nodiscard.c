// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `[[nodiscard]]` and `warn_unused_result` on the header's declarations only: attributes that change no type
#include "headers/own_text_redeclared_nodiscard.h"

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
  CERASTES_CHECK(down == 1);
  return 0;
}
