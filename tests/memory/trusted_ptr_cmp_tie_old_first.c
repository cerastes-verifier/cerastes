// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as narrowed after Audit P2 (M4.6 session 9, question 663): the frame tie spelled with `old` first, `old(*pp) == *pp` under `owns(*pp)`: the same tie as `*pp == old(*pp)`, accepted (the classification is by operands, not by their order); the caller reads the cell back
// Pre-registered before any run on frozen/p5: verifies in both modes (UNSURE until p5: p4 accepts the `*pp == old(*pp)` order)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void keep(char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_old(*pp) == *pp);

int use(void)
    CERASTES_ENSURES(r, r == 5)
{
  char x = 5;
  char *p = &x;
  keep(&p);
  return *p;
}
