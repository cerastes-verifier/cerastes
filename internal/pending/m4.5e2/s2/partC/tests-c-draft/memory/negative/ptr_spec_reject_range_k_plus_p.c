// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_var.c
// Pins: 0065 item 8 (OPEN, edg-backend report 5 Q1): `owns_range(k + p, n)`, the integer first: the record names `p + k` and `&p[k]`, so the encoder refuses it with "write the pointer first"
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probe r05; the default build is a refusal) UNSURE: DEPENDS ON Q1: if the orchestrator says `k + p` is accepted, delete this file and add `k + p` to ptr_spec_range_offset_var.c
#include <cerastes.h>

int f(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && cerastes_owns_range(k + p, n))  // <- here
{
  (void)p;
  return n;
}
