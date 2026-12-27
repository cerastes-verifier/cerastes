// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a quote and a double quote as character literals on `#define` lines above the include
#include <cerastes.h>
#define OWN_TEXT_QUOTE '\''
#define OWN_TEXT_DQUOTE '"'
#include "headers/own_text_api.h"

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3 && OWN_TEXT_QUOTE == 39 && OWN_TEXT_DQUOTE == 34);
  return 0;
}
