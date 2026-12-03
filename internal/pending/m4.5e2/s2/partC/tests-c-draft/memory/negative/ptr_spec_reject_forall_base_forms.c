// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L35
// expect: rejected cerastes-unsupported_expression @ L43
// expect: rejected cerastes-unsupported_expression @ L49
// expect: rejected cerastes-unsupported_annotation @ L58
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_offset_args.c
// Pins: 0065 items 7 and 10 (question 491; edg-backend report 5 Q3): the pointer argument of a quantifier may be `&a[c]`, `&p[c]`, `a + c`, `p + c` over a base the position accepts: NOT `p - c` (Q3), not a conditional or other nested arithmetic, not a global array or the result as the base in a contract, not an offset that reads memory, not `&x` of a cell
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes a03, a10, a11, a12, a13, a09 (gate open); each row at its clause line) UNSURE: `f_sub` (the `p - c` argument) DEPENDS ON Q3: if the orchestrator says `p - c` is accepted for quantifiers and applications, delete `f_sub` and move its form to the positives
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int g[8];

int f_sub(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, p - 1, n - 1))  // <- here
{
  (void)p;
  return 0;
}

int f_cond(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, n > 5 ? p + 1 : p, n - 1))  // <- here
{
  (void)p;
  return 0;
}

int f_global(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, g + 1, 3))  // <- here
{
  (void)p;
  return 0;
}

const int *f_result(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_forall(nonneg, r + 1, 1))  // <- here
{
  return p;
}

int f_memory(const int *p, int *q, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_owns(*q) && cerastes_forall(nonneg, p + *q, 1))  // <- here
{
  (void)p;
  return 0;
}

int f_cell(void)
{
  int x = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, &x, 1));  // <- here
  return x;
}
