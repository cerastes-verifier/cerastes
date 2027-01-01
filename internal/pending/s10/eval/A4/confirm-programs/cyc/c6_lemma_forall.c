#include <cerastes.h>

CERASTES_PURE bool zero(int i, const int *p, int n)
{
  return !(0 <= i && i < n) || p[i] == 0;
}

CERASTES_LEMMA(void all_zero(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n) && cerastes_forall(zero, p, n))
    CERASTES_DECREASES(n)
{
  all_zero(p, n);
})

CERASTES_LEMMA(void all_zero2(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n) && cerastes_forall(zero, p, n))
    CERASTES_DECREASES(n)
{
  if (n != 0) {
    all_zero2(p, n - 1);
  }
})

CERASTES_LEMMA(void all_zero3(const int *p, int n)
    CERASTES_REQUIRES(n < 1000 && cerastes_reads_range(p, 2))
    CERASTES_ENSURES(cerastes_reads_range(p, 2) && p[0] == 0)
    CERASTES_DECREASES(1000 - n)
{
  if (n < 999) {
    all_zero3(p, n + 1);
  } else {
    all_zero3(p, n);
  }
})

CERASTES_LEMMA(void ok_zero(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n) && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n) && cerastes_forall(zero, p, n))
    CERASTES_DECREASES(n)
{
  if (n != 0) {
    ok_zero(p, n - 1);
  }
})

int main(void)
{
  return 0;
}
