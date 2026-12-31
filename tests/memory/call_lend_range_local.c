// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 3 (E19): a call that lends a range together with the address of a local; a second range held for reading; a pointer lent through a local and advanced
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>

void one_range_three_places(unsigned long *rp, int n_pre, int *o_n CERASTES_MUST_INIT, unsigned long *o_ret CERASTES_MUST_INIT, unsigned long *o_i CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_n) && cerastes_owns(*o_ret) && cerastes_owns(*o_i) && n_pre > 0 && cerastes_owns_range(rp, n_pre))
    CERASTES_ENSURES(cerastes_owns(*o_n) && cerastes_owns(*o_ret) && cerastes_owns(*o_i) && cerastes_owns_range(rp, n_pre) && *o_ret <= 1);

unsigned long lend_one_range(unsigned long *rp, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(rp, n))
    CERASTES_ENSURES(res, cerastes_owns_range(rp, n) && res <= 1)
{
  unsigned long ret = 0;
  unsigned long i = 0;
  int k = n;
  one_range_three_places(rp, n, &k, &ret, &i);
  return ret;
}

void two_ranges_one_place(unsigned long *rp, const unsigned long *ap, int n, unsigned long *o_ret CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_ret) && n > 0 && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n))
    CERASTES_ENSURES(cerastes_owns(*o_ret) && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n) && *o_ret <= 1);

unsigned long lend_two_ranges(unsigned long *rp, const unsigned long *ap, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n))
    CERASTES_ENSURES(res, cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n) && res <= 1)
{
  unsigned long ret;
  two_ranges_one_place(rp, ap, n, &ret);
  return ret;
}

void advance(const char **o_s, const char *s0, unsigned long n0)
    CERASTES_REQUIRES(cerastes_owns(*o_s) && cerastes_reads_range(s0, n0))
    CERASTES_ENSURES(cerastes_owns(*o_s) && cerastes_reads_range(s0, n0) && *o_s == s0 + n0);

const char *lend_and_advance(const char *s, unsigned long n)
    CERASTES_REQUIRES(cerastes_reads_range(s, n))
    CERASTES_ENSURES(res, cerastes_reads_range(s, n) && res == s + n)
{
  const char *t = s;
  advance(&t, s, n);
  return t;
}
