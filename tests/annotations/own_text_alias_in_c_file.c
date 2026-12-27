// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a header's alias of a contract macro, used in this file below the includes
#include "headers/own_text_alias.h"

int twice(void)
    OWN_TEXT_ENSURES(r, r == 6);

int twice(void)
{
  return 2 * cap();
}

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = twice();
  CERASTES_CHECK(v == 6);
  return 0;
}
