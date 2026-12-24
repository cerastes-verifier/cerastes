// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0076 item 19 (questions 828 and 831): in C++ an `inline` function with external linkage has one definition, the one verified here, so a parameter of it that keeps nothing lets nothing leave
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

inline void hold([[maybe_unused]] int* p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p))
{
}

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void where(void)
{
  static int s;
  int* g = get();
  s = 3;
  hold(&s);
  *g = 5;
  CERASTES_CHECK(s == 3);
}
