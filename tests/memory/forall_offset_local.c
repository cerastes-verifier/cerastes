// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8, question 2243 (c): the way out for the two refused forms in the opened positions: a local pointer `q = p + 1` and a local length `strlen(s)` set before the clause are accepted under `||`, in an invariant and in a `check`
// Pre-registered from record 0086 and question 2243 (c) (test-mutator-1), before the code
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool no_a(size_t k, const char *s, size_t n)
{
  return !(k < n) || s[k] != 'a';
}

void offset_in_local(const int *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_forall(nonneg, p, 3))
    CERASTES_ENSURES(cerastes_reads_range(p, 3))
{
  [[maybe_unused]] const int *q = p + 1;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(nonneg, q, 2))
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, q, 2));
  (void)p;
  (void)q;
  (void)c;
}

void length_in_local(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  size_t len = strlen(s);
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(no_a, s, len))
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  CERASTES_CHECK(c > 0 || cerastes_forall(no_a, s, len));
  (void)s;
  (void)len;
  (void)c;
}

void caller(void)
{
  int a[3] = {1, 2, 3};
  offset_in_local(a, 0);
  length_in_local("bb", 0);
  (void)a[0];
}
