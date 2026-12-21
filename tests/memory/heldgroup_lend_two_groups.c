// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design 2.1, one subtracted term per held group, the order of the group rows): a function that holds a const array and a literal lends `*p` beside both
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  (void)K[i];
  (void)"abc"[0];
  set(p);
}

int main(void)
{
  return 0;
}
