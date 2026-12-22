// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (4)(a) names with letters outside ASCII that the front end, gcc and clang all take as one name (`größe`, `été`, `öl`) stay accepted, and so does any character in a comment, a character or string literal and a header name
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and A3's i1_times_direct.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: verifies.
#include <cerastes.h>

// a comment with characters that are in no name: × and a no-break space ( )
#if 0
#include <größe×.h> // ×1
"×1'0 /*" '×' /* ×1'0 */
#endif

int größe(int été)
    CERASTES_REQUIRES(0 <= été && été < 10)
    CERASTES_ENSURES(r, r == été + 1)
{
  int öl = été;
  return öl + 1;
}
