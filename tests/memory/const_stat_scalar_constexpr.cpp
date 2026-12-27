// expect: verified
// expect: native-ok
// Pins: `constexpr` and `inline constexpr` variables whose addresses are taken, a `static constexpr` local too
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

constexpr int K = 5;
inline constexpr int L = 6;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int local()
    CERASTES_ENSURES(r, r == 7)
{
  static constexpr int k = 7;
  const int *p = &k;
  return *p;
}

int main()
{
  int a = get(&K);
  int b = get(&L);
  int c = local();
  CERASTES_CHECK(a == 5 && b == 6 && c == 7);
  (void)(a + b + c);
  return 0;
}
