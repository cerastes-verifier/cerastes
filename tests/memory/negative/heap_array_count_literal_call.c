// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23
// c-only: compound literals are C only (a GNU extension in C++)
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (H1 audit issue 3, FIXED by the audit's fix batch): a count with a call inside a compound literal, `(int){bump(&c)} * sizeof(int)`: refused at the call's line (the call would run twice), never approximated; the tag and the line only (see heap_array_count_literal_incr.c)
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe a2_literal_call.c (exit 2, `cerastes-unsupported_expression` at the call)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int bump(int *c)
    CERASTES_REQUIRES(cerastes_owns(*c) && 1 <= *c && *c <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*c) && *c == cerastes_old(*c) + 1 && r == cerastes_old(*c));

int f(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int c = 1;
  int *p = (int *)malloc((int){bump(&c)} * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  p[1] = 7;
  free(p);
  return 0;
}
