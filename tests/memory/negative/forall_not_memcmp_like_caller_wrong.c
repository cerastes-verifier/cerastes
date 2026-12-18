// expect: error postcondition @ L31
// mode: c23, c++20
// twin: tests/memory/forall_not_memcmp_like.c
// Pins: 0075 item 14 (the fast twin of the memcmp-like positive, session 6): `my_memcmp` is declared with the positive's contract and no body, and its caller claims `r == 1` for a range compared with itself, which the contract gives as `r == 0`: postcondition at cmp_self's return. The fault is in the caller, so the quantifier's proof of the loop is not part of the run (the slow twins in tests/long/ fail inside it)
// Pre-registered from record 0075 item 14 and question 646 (option b, the orchestrator's follow-up), before any run: postcondition at the return of cmp_self; probed on frozen/c2 in c23 before the file was written (the earlier form with the body kept took 77 s under load, the same as the positive, so the body was dropped)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool eq(const char *a, const char *b, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(same_at, a, b, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(same_at, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || (a[i] == b[i] && eq(a, b, i + 1, n));
}

int my_memcmp(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && (r == 0) == eq(a, b, 0, n));

int cmp_self(const char *x, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(x, n))
    CERASTES_ENSURES(r, cerastes_reads_range(x, n) && r == 1)
{
  return my_memcmp(x, x, n);  // <- here
}
