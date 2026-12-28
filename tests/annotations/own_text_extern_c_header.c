// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a header whose text stands in `extern "C" {` under `#ifdef __cplusplus`, and `[[` follows it
#include "headers/own_text_extern_c.h"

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
