// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8, question 2243 (c): what stays accepted in the positions that were there before item 8: `p + 1` and `cerastes_strlen(s)` as arguments of a quantifier on the right of `||` and in a `?:` arm of a contract, and in a plain conjunct of an invariant and of a `check`
// Pre-registered from record 0086 and question 2243 (c) (test-mutator-1), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool no_a(size_t k, const char *s, size_t n)
{
  return !(k < n) || s[k] != 'a';
}

void offset_in_contract(const int *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && (c > 0 || cerastes_forall(nonneg, p + 1, 2)) && (c > 0 ? cerastes_forall(nonneg, &p[1], 2) : 1))
    CERASTES_ENSURES(cerastes_reads_range(p, 3) && (c > 0 || cerastes_forall(nonneg, p + 1, 2)) && (c > 0 ? cerastes_forall(nonneg, &p[1], 2) : 1))
{
  (void)p;
  (void)c;
}

void length_in_contract(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && (c > 0 || cerastes_forall(no_a, s, cerastes_strlen(s))) && (c > 0 ? cerastes_forall(no_a, s, cerastes_strlen(s)) : 1))
    CERASTES_ENSURES(cerastes_string(s) && (c > 0 || cerastes_forall(no_a, s, cerastes_strlen(s))) && (c > 0 ? cerastes_forall(no_a, s, cerastes_strlen(s)) : 1))
{
  (void)s;
  (void)c;
}

void plain_clauses(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  int a[3] = {1, 2, 3};
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2 && cerastes_forall(nonneg, a + 1, 2) && cerastes_forall(no_a, s, cerastes_strlen(s)))
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 2) && cerastes_forall(no_a, s, cerastes_strlen(s)));
  (void)a[0];
  (void)s;
}

void caller(void)
{
  int a[3] = {1, 2, 3};
  offset_in_contract(a, 0);
  offset_in_contract(a, 1);
  length_in_contract("bb", 0);
  plain_clauses("bb");
  (void)a[0];
}
