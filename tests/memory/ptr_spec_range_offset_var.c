// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 8 (S52 (a); session 2's ptr_spec_range_offset_var.c with ptr_spec_reads_range_offset.c merged in): the offset is a parameter `k` (held to the count's rule), spelled `&p[k]` and `p + k`, with `0 <= k` stated; `at_k` states NO `0 <= k` (a SYMBOLIC k that may be negative is accepted: the shape line's `0 <= k` is a row of every call, so the twin ptr_spec_range_offset_neg_k_wrong.c passes -1 and fails at the call); `reads_range(p + 1, n)` of a const pointee, the caller's `reads_range(q, m)` lends the one-element sub-range at offset 1 and its value is observed
// Pre-registered from record 0065 items 8 to 10 (Part C), before any run: verifies. UNSURE: whether the second call after a call that returned the sub-range at offset 2 sees it again (it is the call-return framing the spike S52 (a) checked once)
// Added by test-mutator-2 (Task 3 item 2, record 0065 item 8 as amended in session 3: the Builder drops a constant-zero offset to absent, so the atoms are the same bytes): `zero_add` pairs `owns_range(p + 0, n)` in the requires with `owns_range(p, n)` in the ensures, `zero_addr` pairs `owns_range(&p[0], n)` with `owns_range(p + 0, n)`, and `use_zero` calls them; all three verify (a function inside an existing positive, not a file: the pairing of a zero offset with no offset is the record's rule, and its failing twin is the refused pairing of two NON-zero offsets, ptr_spec_reject_partner_offsets.c)
#include <cerastes.h>

int at_addr(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[k], n) && 0 <= k && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(&p[k], n) && r == p[k])
{
  (void)n;
  return p[k];
}

int at_add(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && r == p[k])
{
  (void)n;
  return p[k];
}

int at_k(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && r == p[k])
{
  (void)n;
  return p[k];
}

int use(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 4 <= m)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)m;
  (void)at_addr(q, 2, 2);
  (void)at_add(q, 2, 2);
  return at_k(q, 2, 2);
}

int second(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && r == p[1])
{
  (void)n;
  return p[1];
}

int use_reads(const int *q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(q, m) && 2 <= m)
    CERASTES_ENSURES(r, cerastes_reads_range(q, m) && r == q[1])
{
  (void)m;
  return second(q, 1);
}

int zero_add(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 0, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == n)
{
  (void)p;
  return n;
}

int zero_addr(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[0], n))
    CERASTES_ENSURES(r, cerastes_owns_range(p + 0, n) && r == n)
{
  (void)p;
  return n;
}

int use_zero(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m))
    CERASTES_ENSURES(r, cerastes_owns_range(q, m) && r == m)
{
  (void)zero_add(q, m);
  return zero_addr(q, m);
}
