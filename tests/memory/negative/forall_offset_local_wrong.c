// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/forall_offset_local.c
// Pins: record 0086 item 8, question 2243 (c): through the pointer set before the clause the quantifier is still checked: one element past the range is refused
// Pre-registered (test-mutator-1) before this file's first run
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
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, q, 3));  // <- here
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
