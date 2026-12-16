// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 1's exception (F1; question 261): the copy-loop invariant over two character ranges: a[k] == b[k] reads the later class's element under C's integer promotion char to int, a value-preserving conversion (no conversion row), so the quantifier is the one tests/memory/forall_copy_loop.c builds for int; the same function in a requires and an ensures was accepted before
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at_c(int k, const char *a, const char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void copy_c(char *dst, const char *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_at_c, dst, src, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_at_c, dst, src, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    dst[i] = src[i];
    i++;
  }
}


CERASTES_PURE bool same_at_s(int k, const signed char *a, const signed char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void copy_s(signed char *dst, const signed char *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_at_s, dst, src, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_at_s, dst, src, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    dst[i] = src[i];
    i++;
  }
}


CERASTES_PURE bool same_at_u(int k, const unsigned char *a, const unsigned char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void copy_u(unsigned char *dst, const unsigned char *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_at_u, dst, src, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_at_u, dst, src, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    dst[i] = src[i];
    i++;
  }
}
