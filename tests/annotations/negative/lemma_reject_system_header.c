// expect: rejected cerastes-ghost @ tests/annotations/headers/lemma_sys_pragma.h:L3
// mode: c23, c++20
// twin: tests/annotations/lemma_own_header.c
// Pins: 0074 item 18 and item 16 R2 ("nothing outside the program's own code may carry the mark", `ghost_in_system_file`): a lemma written in a `#pragma GCC system_header` user header is refused, `ghost`, at the header's line, before the lemma is read (the call in `use` is not reported). A system header's functions are not verified, so a lemma there would be nothing but a claim; the twin `lemma_own_header.c` is the same lemma in a header without the pragma, which verifies
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-ghost` at line 3 of the header (the lemma's line), as `ghost_reject_header_pragma.c` does for a ghost local. The pragma's own refusal (`system_header_pragma_in_verify`) is not reported: the sweep runs first (Audit L's probe t/t11.c printed one error). No native-ok: the pragma header is a header error there, as in the precedent (`ghost_reject_header_pragma.c`)
#include <cerastes.h>
#include "../headers/lemma_sys_pragma.h"

int use(int x)
    CERASTES_REQUIRES(0 <= x)
{
  CERASTES_GHOST(lemma_in_system_header(x));
  return x;
}
