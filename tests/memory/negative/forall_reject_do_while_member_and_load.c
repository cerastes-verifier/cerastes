// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_annotation @ L39
// mode: c23, c++20
// twin: tests/memory/forall_do_while.c
// Pins: record 0086 item 8 (c): in the invariant of a `do ... while (0)`, as in a `check`, a quantifier over members and one with an argument that reads memory stay refused
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-7), before its first run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
};

CERASTES_PURE bool member_nonneg(int i, const struct S *a, int n)
{
  return !(0 <= i && i < n) || a[i].x >= 0;
}

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void member(const struct S *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n))
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  CERASTES_INVARIANT(cerastes_forall(member_nonneg, a, n))
  do {
    (void)a;
  } while (0);
  (void)n;
}

void argument_reads_memory(const int *a, const int *len)
    CERASTES_REQUIRES(cerastes_reads(*len) && 0 <= *len && *len <= 8 && cerastes_reads_range(a, 8))
    CERASTES_ENSURES(cerastes_reads(*len) && cerastes_reads_range(a, 8))
{
  CERASTES_INVARIANT(cerastes_forall(nonneg, a, *len))
  do {
    (void)a;
  } while (0);
  (void)len;
}
