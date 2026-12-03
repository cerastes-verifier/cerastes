// expect: rejected cerastes-unsupported_annotation @ L10
// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 items 1, 7 and 8 (question 493; edg-backend report 5 Q2): a `pure` function's own requires and ensures stay closed to range and element atoms at an offset (M4.5f1)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r22, e24 (gate open)) UNSURE: DEPENDS ON Q2 (confirmed by the record: item 1; a different answer from the orchestrator removes this file)
#include <cerastes.h>

CERASTES_PURE int range_pure(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_reads_range(p + 1, n))  // <- here
{
  return p[1];
}

CERASTES_PURE int elem_pure(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_reads(p[1]))  // <- here
{
  return p[1];
}
