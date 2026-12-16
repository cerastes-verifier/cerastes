// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0060 item 11 over the three character types (item 1): a loop that reads p[i] over a reads_range parameter and counts the bytes equal to v, with its invariants and its measure
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int count_c(const char *p, int n, char v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  int i = 0;
  int hits = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= hits && hits <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i] == v) {
      hits++;
    }
    i++;
  }
  return hits;
}


int count_s(const signed char *p, int n, signed char v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  int i = 0;
  int hits = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= hits && hits <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i] == v) {
      hits++;
    }
    i++;
  }
  return hits;
}


int count_u(const unsigned char *p, int n, unsigned char v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  int i = 0;
  int hits = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= hits && hits <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i] == v) {
      hits++;
    }
    i++;
  }
  return hits;
}
