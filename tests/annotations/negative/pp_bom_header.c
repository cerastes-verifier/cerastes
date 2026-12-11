// expect: rejected cerastes-preprocessor_state_change @ tests/annotations/headers/pp_bom.h:L1
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G2 finding 4): a UTF-8 byte order mark glued to the first token of a header (tests/annotations/headers/pp_bom.h starts with EF BB BF then `_Pragma("push_macro(...)")`): the front end strips the mark and expands the operator, so the scan must not read the mark as part of the identifier: refused at the header's line 1
// Pre-registered from Audit G2 (auditor-report-4.md, probes audit-g2/d07_bom_pragma.c (the probe puts the mark in the main file; a test file cannot, its header lines come first, so the mark is at the start of an included header)), before any run (the fix build g3 does not exist yet): `cerastes-preprocessor_state_change` at the line the fix will report, the macro use's line or the token's line in the own file; the edg-backend confirms the lines and a hand correction is possible (question 160)
#include <cerastes.h>
#include "../headers/pp_bom.h"

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
