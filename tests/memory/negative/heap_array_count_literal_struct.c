// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23
// c-only: compound literals are C only (a GNU extension in C++)
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (H1 audit issue 3, FIXED by the audit's fix batch): a count with an effect inside a structure compound literal, `((struct S){n++}).k * sizeof(int)`: refused at the call's line, never approximated; the tag and the line only (see heap_array_count_literal_incr.c)
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe a3_literal_struct.c (exit 2, `cerastes-unsupported_expression` at the call)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int k; };
int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int m = n;
  int *p = (int *)malloc(((struct S){n++}).k * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  p[m] = 7;
  free(p);
  return 0;
}
