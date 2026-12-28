// expect: verified
// expect: native-ok
// mode: c++20
// Pins: question 842 (record 0076, "Amended by S18"): the last header ends in the `}` of a namespace, and `[[` follows it
#include "headers/own_text_namespace_end.h"

[[maybe_unused]] static int helper(void)
{
  return 0;
}

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
