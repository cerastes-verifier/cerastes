// expect: rejected cerastes-unsupported_type @ L11
// mode: c23
// c-only: a `volatile` parameter draws the warning `volatile_func_param_deprecated` in C++20 only; the global and the local forms cover C++
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (a `volatile` count is refused: it is read twice and the two reads must give one value) and decision 0010 item 2: a `volatile int` parameter is refused where it is declared, `unsupported_type` at the declaration's line, not at the allocation (the front end's rule is first; `reads_volatile` in the encoder is the backstop no program reaches today)
// Pre-registered from record 0065 item 16 and decision 0010 item 2, before any run; the tag and the line are the declaration's (probe by edg-backend-2, 2026-12-04)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(volatile int n)  // <- here
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}
