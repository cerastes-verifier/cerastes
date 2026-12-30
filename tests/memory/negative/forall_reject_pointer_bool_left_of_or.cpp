// expect: rejected cerastes-unsupported_annotation @ L27
// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L43
// mode: c++20
// twin: tests/memory/forall_pointer_loads_positions.c
// Pins: record 0086 item 8, question 2239: on the left of `||` in a contract, a quantifier is refused at its line where an argument compares a pointer (`p != nullptr`) or its function converts one to `bool` (`static_cast<bool>(q)`, `bool(q)`)
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-8), before its first run
#include <cerastes.h>

CERASTES_PURE bool flagged(int i, const int *a, int n, bool f)
{
  return !(0 <= i && i < n) || f || a[i] >= 0;
}

CERASTES_PURE bool cast_static(int i, const int *a, int n, const int *q)
{
  return !(0 <= i && i < n) || (static_cast<bool>(q) && a[i] >= 0);
}

CERASTES_PURE bool cast_function(int i, const int *a, int n, const int *q)
{
  return !(0 <= i && i < n) || (bool(q) && a[i] >= 0);
}

void argument(const int *a, const int *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(flagged, a, 2, p != nullptr) || c > 0))
{
  (void)a;
  (void)p;
}

void of_static_cast(const int *a, const int *q, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(cast_static, a, 2, q) || c > 0))
{
  (void)a;
  (void)q;
}

void of_function_cast(const int *a, const int *q, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(cast_function, a, 2, q) || c > 0))
{
  (void)a;
  (void)q;
}
