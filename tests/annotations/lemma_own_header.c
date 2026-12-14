// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 R2 (the control of `lemma_reject_system_header.c`): the same lemma in an own header (no pragma) is the program's own code: it is read, verified at its own lines and called here, and the caller relies on its postcondition (`x < 1001`)
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: verifies in both modes: a lemma in an own header is the program's own code (Audit L's probe t/t10.c verified a lemma in an own header and reported its failing postcondition at the header's line). UNSURE: that the harness accepts a `.h` beside the test (`headers/` is the precedent of `ghost_sys_pragma.h`)
#include <cerastes.h>
#include "headers/lemma_own.h"

int use(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  CERASTES_GHOST(lemma_in_own_header(x));
  CERASTES_CHECK(x < 1001);
  return x + 1;
}
