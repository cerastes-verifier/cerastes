// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668, Audit D2's int_cell: a function that reads a literal lends `*p` (owns, int) to a callee that writes it and gets it back; the value read back holds
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  (void)"abc"[0];
  set(p);
}

int main(void)
{
  return 0;
}
