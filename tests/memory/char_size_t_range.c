// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0060 item 3 and 0022 over the three character types (item 1): size_t counts and a size_t index over a character range (a bound n <= 100 and never 0 <= n: the compilers' -Wtype-limits), i - 1 under 0 < i, a count n + 1 under n <= 100 (the overflow row of the contract), an unsigned count in a second function
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int first_c(const char *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

int at_c(const char *p, size_t n, size_t i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100 && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[i])
{
  (void)n;
  return p[i];
}

int prev_c(const char *p, size_t n, size_t i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100 && 0 < i && i <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{
  (void)n;
  int v = p[i - 1];
  return v - v;
}

int second_c(const char *p, size_t n)
    CERASTES_REQUIRES(n <= 100 && cerastes_reads_range(p, n + 1))
    CERASTES_ENSURES(r, r == 0)
{
  return p[n] - p[n];
}

int last_c(const char *p, unsigned n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[n - 1])
{
  return p[n - 1];
}


int first_s(const signed char *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

int at_s(const signed char *p, size_t n, size_t i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100 && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[i])
{
  (void)n;
  return p[i];
}

int prev_s(const signed char *p, size_t n, size_t i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100 && 0 < i && i <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{
  (void)n;
  int v = p[i - 1];
  return v - v;
}

int second_s(const signed char *p, size_t n)
    CERASTES_REQUIRES(n <= 100 && cerastes_reads_range(p, n + 1))
    CERASTES_ENSURES(r, r == 0)
{
  return p[n] - p[n];
}

int last_s(const signed char *p, unsigned n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[n - 1])
{
  return p[n - 1];
}


int first_u(const unsigned char *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

int at_u(const unsigned char *p, size_t n, size_t i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100 && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[i])
{
  (void)n;
  return p[i];
}

int prev_u(const unsigned char *p, size_t n, size_t i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100 && 0 < i && i <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{
  (void)n;
  int v = p[i - 1];
  return v - v;
}

int second_u(const unsigned char *p, size_t n)
    CERASTES_REQUIRES(n <= 100 && cerastes_reads_range(p, n + 1))
    CERASTES_ENSURES(r, r == 0)
{
  return p[n] - p[n];
}

int last_u(const unsigned char *p, unsigned n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[n - 1])
{
  return p[n - 1];
}
