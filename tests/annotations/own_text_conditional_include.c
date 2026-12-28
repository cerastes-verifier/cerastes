// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a conditional with an `#error` under it, and the include under a conditional
#
#ifdef __cplusplus
#if __cplusplus < 202002L
#error "needs C++20"
#endif
#endif
#pragma GCC diagnostic push
#pragma GCC diagnostic pop
#include "headers/own_text_api.h"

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
