// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/call_lend_range_empty.c
// Pins: record 0086 item 3: one element more than the caller holds is lent beside a local's address; two rows with one message fail (the range's bound and the permission over its elements)
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>

void own_with_local(int *a, int n, int *k)
    CERASTES_REQUIRES(cerastes_owns(*k) && n >= 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*k) && n >= 0 && cerastes_owns_range(a, n));

void read_with_local(const int *a, int n, int *k)
    CERASTES_REQUIRES(cerastes_owns(*k) && n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*k) && n >= 0 && cerastes_reads_range(a, n));

void owned(int *a, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(0 <= n && n < 100 && cerastes_owns_range(a, n))
{
  int k = 0;
  own_with_local(a, n + 1, &k);
  k = 1;
  (void)k;
}

void borrowed(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(0 <= n && n < 100 && cerastes_reads_range(a, n))
{
  int k = 0;
  read_with_local(a, n, &k);
  k = 1;
  (void)k;
}
