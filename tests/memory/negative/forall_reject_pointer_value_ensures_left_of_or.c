// expect: rejected cerastes-unsupported_annotation @ L47
// expect: rejected cerastes-unsupported_annotation @ L55
// expect: rejected cerastes-unsupported_annotation @ L65
// expect: rejected cerastes-unsupported_annotation @ L72
// expect: rejected cerastes-unsupported_annotation @ L79
// expect: rejected cerastes-unsupported_annotation @ L87
// expect: rejected cerastes-unsupported_annotation @ L95
// mode: c23, c++20
// twin: tests/memory/forall_pointer_loads_positions.c
// Pins: record 0086 item 8, question 2239: on the left of `||` in a contract, a quantifier whose function uses the value of a pointer argument (compares it, selects by it) is refused at its line; `f` below compares a pointer whose object `free` has ended
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-8), before its first run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool apart(int i, const int *a, int n, const int *q)
{
  return !(0 <= i && i < n) || (q != NULL && a[i] >= 0);
}

CERASTES_PURE bool based(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || (a != NULL && a[i] >= 0);
}

CERASTES_PURE bool either(int i, const int *a, int n, const int *q)
{
  return !(0 <= i && i < n) || ((q ?: a) != NULL && a[i] >= 0);
}

struct cell {
  int v;
};

CERASTES_PURE bool of_cell(int i, const int *a, int n, const struct cell *t)
{
  return !(0 <= i && i < n) || (t != NULL && a[i] >= 0);
}

CERASTES_PURE bool of_table(int i, const int *a, int n, int (*const *t)(void))
{
  return !(0 <= i && i < n) || (t != NULL && a[i] >= 0);
}

void f(const int *a, int *q, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_owns_block(q))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(apart, a, 2, q) || c > 0))
{
  free(q);
  (void)a;
  (void)c;
}

void in_requires(const int *a, const int *q, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && (cerastes_forall(apart, a, 2, q) || c > 0))
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  (void)q;
  (void)c;
}

CERASTES_PURE bool in_pure_ensures(const int *a, int n, const int *q)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_forall(apart, a, n, q) || !r)
{
  return n < 0 && q == NULL && a == NULL;
}

void own_base(const int *a, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(based, a, 2) || c > 0))
{
  (void)a;
}

void by_selection(const int *a, const int *q, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(q, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(q, 2) && (cerastes_forall(either, a, 2, q) || c > 0))
{
  (void)a;
  (void)q;
}

void structure_pointer(const int *a, const struct cell *t, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(of_cell, a, 2, t) || c > 0))
{
  (void)a;
  (void)t;
}

void pointer_to_function_pointers(const int *a, int (*const *t)(void), int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(of_table, a, 2, t) || c > 0))
{
  (void)a;
  (void)t;
}
