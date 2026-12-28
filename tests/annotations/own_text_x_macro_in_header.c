// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): an X-macro list that a header configures and includes itself: the way out of 1717
#include "headers/own_text_color_contract.h"

int first_color(void)
{
  return (int)OWN_TEXT_RED;
}

int main(void)
{
  [[maybe_unused]] int v = first_color();
  CERASTES_CHECK(v == 0);
  return 0;
}
