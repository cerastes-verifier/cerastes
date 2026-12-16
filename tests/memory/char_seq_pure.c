// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 7 (tests/annotations/seq_range_to_seq.c's shape) over the three character types (item 1): a pure function from a character range to cerastes_seq(char), cerastes_seq(signed char) and cerastes_seq(unsigned char), len(r) == n, a check on the sequence's length
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE cerastes_seq(char) seq_of_range_c(const char *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(char) : cerastes_seq_concat(seq_of_range_c(a, n - 1), cerastes_seq_of(char, a[n - 1]));
}

int range_length_c(const char *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == n)
{
  (void)a;
  CERASTES_CHECK(cerastes_seq_len(seq_of_range_c(a, n)) == n);
  return n;
}


CERASTES_PURE cerastes_seq(signed char) seq_of_range_s(const signed char *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(signed char) : cerastes_seq_concat(seq_of_range_s(a, n - 1), cerastes_seq_of(signed char, a[n - 1]));
}

int range_length_s(const signed char *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == n)
{
  (void)a;
  CERASTES_CHECK(cerastes_seq_len(seq_of_range_s(a, n)) == n);
  return n;
}


CERASTES_PURE cerastes_seq(unsigned char) seq_of_range_u(const unsigned char *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(unsigned char) : cerastes_seq_concat(seq_of_range_u(a, n - 1), cerastes_seq_of(unsigned char, a[n - 1]));
}

int range_length_u(const unsigned char *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == n)
{
  (void)a;
  CERASTES_CHECK(cerastes_seq_len(seq_of_range_u(a, n)) == n);
  return n;
}
