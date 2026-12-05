// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23
// c-only: compound literals are C only (a GNU extension in C++)
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (H1 audit issue 3, FIXED by the audit's fix batch): a count with an effect inside a compound literal, `(int){n++} * sizeof(int)`: the encoder refuses it at the call's line with the effectful-count text (the effect would run twice, in the count and in the size), never approximated; before the fix the same tag and line came from the checker's `reachable twice` text (check.cpp), so this test pins the tag and the line only
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe a1_literal_incr.c (exit 2, `cerastes-unsupported_expression` at the call)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int m = n;
  int *p = (int *)malloc((int){n++} * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  p[m] = 7;
  free(p);
  return 0;
}
