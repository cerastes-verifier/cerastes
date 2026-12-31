// expect: rejected cerastes-unsupported_annotation @ L24
// expect: rejected cerastes-unsupported_annotation @ L31
// expect: rejected cerastes-unsupported_annotation @ L41
// mode: c23, c++20
// twin: tests/memory/forall_pointer_loads_positions.c
// Pins: record 0086 item 8, question 2239: on the left of `||` in a contract (`ensures`, `requires`, a `pure` function's `ensures`), a quantifier with an argument that compares a pointer is refused at its line
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-8), before its first run
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
typedef bool truth_t; /* the type of a comparison in this language */
#else
typedef int truth_t;
#endif

CERASTES_PURE bool flagged(int i, const int *a, int n, truth_t f)
{
  return !(0 <= i && i < n) || f || a[i] >= 0;
}

void in_ensures(const int *a, const int *const *s, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(s, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(s, 2) && (cerastes_forall(flagged, a, 2, s[0] != NULL) || c > 0))
{
  (void)a;
  (void)s;
}

void in_requires(const int *a, const int *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && (cerastes_forall(flagged, a, 2, p != NULL) || c > 0))
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  (void)p;
  (void)c;
}

CERASTES_PURE bool in_pure_ensures(const int *a, int n, const int *p)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_forall(flagged, a, n, p != NULL) || !r)
{
  return n < 0 && p == NULL && a == NULL;
}
