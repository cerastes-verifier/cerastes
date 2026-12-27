// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a number with digit separators on a `#define` line above the include
#include <cerastes.h>
#define OWN_TEXT_BIG 1'000'000
#include "headers/own_text_api.h"

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3 && OWN_TEXT_BIG == 1000000);
  return 0;
}
