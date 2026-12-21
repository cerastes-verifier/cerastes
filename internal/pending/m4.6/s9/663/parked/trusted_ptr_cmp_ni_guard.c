// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the `not_invalidating` marker beside a guarded atom (`c > 0 ? owns(*a) : 1`) on a bodiless declaration (probed on frozen/base: the trusted method's `ensures` holds the spliced `a->b == old(a->b)` and its guarded second level inside the guard's arm): the spliced equalities are frame ties `P == old(P)` at STRONG polarity under the arm, accepted whatever `P`'s ownership; the caller learns `m.b == NULL` after `maybe(&m, 1)` from the tie alone
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the frame tie) and record 0058 item 2 (the marker's implicit ties), before any run on the new binary: verifies in both modes (the baseline verifies it)
#include <cerastes.h>
#include <stdlib.h>

struct leaf {
  int *x CERASTES_OWNING;
  int k;
};

struct mid {
  struct leaf *b CERASTES_OWNING;
  int m;
};

void maybe(struct mid *a CERASTES_NOT_INVALIDATING, int c)
    CERASTES_REQUIRES(c > 0 ? cerastes_owns(*a) : 1)
    CERASTES_ENSURES(c > 0 ? cerastes_owns(*a) : 1);

int use(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct mid m = {NULL, 0};
  maybe(&m, 1);
  return m.b == NULL ? 1 : 0;
}
