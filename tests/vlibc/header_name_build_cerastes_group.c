// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0083 item 10, question 2156: the `#ifdef __CERASTES__` pattern (the annotation macros defined empty for another compiler) behind a bare <stdlib.h> is accepted: the build reads other text than cerastes only where cerastes's own text stands.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <stdlib.h>
#include "headers/header_name_build_annot.h"

int h(int x)
    CERASTES_REQUIRES(0 <= x && x < 10)
    CERASTES_ENSURES(r, r == x)
{
  return x;  // <- fails
}

int main(void)
{
  return 0;
}
