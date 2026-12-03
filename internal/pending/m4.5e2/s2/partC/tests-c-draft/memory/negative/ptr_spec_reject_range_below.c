// expect: rejected cerastes-unsupported_annotation @ L11
// expect: rejected cerastes-unsupported_annotation @ L18
// expect: rejected cerastes-unsupported_annotation @ L25
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_var.c
// Pins: 0065 items 1, 8 and 9: a range or an element BELOW the pointer (`owns_range(p - k, n)`, `reads_range(p - 1, n)`, `owns(*(p - k))`) is rejected at its C line (M8); write the pointer and the offset as `p` and `p + k`
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r04, e04 (gate open))
#include <cerastes.h>

int f1(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && cerastes_owns_range(p - k, n))  // <- here
{
  (void)p;
  return n;
}

int f2(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p - 1, n))  // <- here
{
  (void)p;
  return n;
}

int f3(int *p, int k)
    CERASTES_REQUIRES(0 <= k && cerastes_owns(*(p - k)))  // <- here
{
  (void)p;
  return k;
}
