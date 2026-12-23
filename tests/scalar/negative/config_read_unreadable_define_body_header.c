// expect: rejected cerastes-preprocessor_scan_incomplete @ tests/scalar/negative/headers/config_unreadable_body.h:L1
// expect: rejected cerastes-preprocessor_scan_incomplete @ tests/scalar/negative/headers/config_unreadable_body.h:L2
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A4 (the c7 fix), the header form: the unreadable replacement list (`0$'"'`) sits in a `#define` of a user header (a verified file): refused with `preprocessor_scan_incomplete`; one cause gives two errors, the file's text at the header's line 1 and the `#define` at its line 2 (the audit's N3, a stated duplicate: the two are the scan's report for the file and for the macro)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A4 (n/h1_header_body.c, its report section 1: "2 x preprocessor_scan_incomplete (h1.h line 1 for the file's text, h1.h line 2 for the `#define`)"), before the first run on c7: the two errors the audit saw, in the header. The test-mutator confirms or corrects the lines on c7 (question 160).
#include <cerastes.h>
#include "headers/config_unreadable_body.h"
#if X + 0
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
