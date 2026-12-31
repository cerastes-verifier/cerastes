// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L42
// expect: rejected cerastes-unsupported_annotation @ L54
// mode: c23, c++20
// twin: tests/memory/forall_do_while.c
// Pins: record 0086 item 8 (c): in the invariant of a `do ... while (0)`, as in a `check`, a read at no index of the quantified variable (`a[0]`, `a[r]`, `*a`) is refused
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-7), before its first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge_first(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= a[0];
}

CERASTES_PURE bool le_at(int i, const int *a, int n, int r)
{
  return !(0 <= i && i < n) || a[i] <= a[r];
}

CERASTES_PURE bool ge_star(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= *a;
}

void first(const int *a, int n, int r)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= r && r < n)
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  CERASTES_INVARIANT(cerastes_forall(ge_first, a, n))
  do {
    (void)a;
  } while (0);
  (void)n;
  (void)r;
}

void at_r(const int *a, int n, int r)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= r && r < n)
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  CERASTES_INVARIANT(cerastes_forall(le_at, a, n, r))
  do {
    (void)a;
  } while (0);
  (void)n;
  (void)r;
}

void star(const int *a, int n, int r)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= r && r < n)
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  CERASTES_INVARIANT(cerastes_forall(ge_star, a, n))
  do {
    (void)a;
  } while (0);
  (void)n;
  (void)r;
}
