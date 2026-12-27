// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 2 and Audit L S3: a `const` local whose address is taken is still a constant expression in C++: in `static_assert` and as an array bound
// Pre-registered from record 0078 item 2 and Audit L S3, before any run
#include <cerastes.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int use(void)
    CERASTES_ENSURES(r, r == 8)
{
  const int k = 5;
  const int *p = &k;
  static_assert(k == 5);
  int z[k] = {1, 2, 3};
  return get(p) + z[2];
}
