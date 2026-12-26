// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two `const` objects of static storage with equal values are two blocks
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int A = 5;
static const int B = 5;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int main(void)
{
  int a = get(&A);
  int b = get(&B);
  CERASTES_CHECK(a == b);
  (void)(a - b);
  return 0;
}
