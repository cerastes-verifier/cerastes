// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): apostrophes above the include, in comments and in an `#error` line that no one reaches
#include <cerastes.h>
// this file's own header doesn't need more than the first line
/* it's a user's header */
#if 0
#error it's the user's
#endif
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
