// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as narrowed after Audit P2 (M4.6 session 9, question 663): a designation spelled `!(r != a)`: a STRONG `==` of the result and an input by polarity (the double negation of `r != a`), accepted like `r == a`; the caller reads through the result
// Pre-registered before any run on frozen/p5: verifies in both modes (UNSURE until p5: p4 may refuse the `!` spelling; the audit of p4 says `!(.. != ..)` is classified like `==` for ties)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

char *id(char *a)
    CERASTES_ENSURES(r, !(r != a));

int use(void)
    CERASTES_ENSURES(r, r == 5)
{
  char x[1] = {5};
  char *q = id(&x[0]);
  return *q;
}
