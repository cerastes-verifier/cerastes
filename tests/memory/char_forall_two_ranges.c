// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0061 item 6 over the three character types (item 1): cerastes_forall over two character ranges in a contract (tests/memory/forall_two_arrays.c's shape): the callee uses it at the last slot it reads, the caller proves it for two equal local arrays
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at_c(int i, const char *a, const char *b, int n)
{
  return !(0 <= i && i < n) || a[i] == b[i];
}

int diff_c(const char *a, const char *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && n > 0 && cerastes_forall(same_at_c, a, b, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == 0)
{
  return a[n - 1] - b[n - 1];
}

int caller_c(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[3] = {1, 2, 3};
  char b[3] = {1, 2, 3};
  return diff_c(a, b, 3);
}


CERASTES_PURE bool same_at_s(int i, const signed char *a, const signed char *b, int n)
{
  return !(0 <= i && i < n) || a[i] == b[i];
}

int diff_s(const signed char *a, const signed char *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && n > 0 && cerastes_forall(same_at_s, a, b, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == 0)
{
  return a[n - 1] - b[n - 1];
}

int caller_s(void)
    CERASTES_ENSURES(r, r == 0)
{
  signed char a[3] = {1, 2, 3};
  signed char b[3] = {1, 2, 3};
  return diff_s(a, b, 3);
}


CERASTES_PURE bool same_at_u(int i, const unsigned char *a, const unsigned char *b, int n)
{
  return !(0 <= i && i < n) || a[i] == b[i];
}

int diff_u(const unsigned char *a, const unsigned char *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && n > 0 && cerastes_forall(same_at_u, a, b, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == 0)
{
  return a[n - 1] - b[n - 1];
}

int caller_u(void)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char a[3] = {1, 2, 3};
  unsigned char b[3] = {1, 2, 3};
  return diff_u(a, b, 3);
}
