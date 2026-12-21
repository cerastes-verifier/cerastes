// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the `not_invalidating` marker beside a `reads` root (probed on frozen/base, the Viper of the trusted method): the marker splices NO equality under `reads` (no `old(` in its `ensures`), so the rule sees no occurrence; a bodiless borrower that only reads is accepted, and the caller still knows `m.b == NULL` afterwards
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the frame tie) and record 0058 item 2 (the marker's implicit ties), before any run on the new binary: verifies in both modes (the baseline verifies it; its trusted method holds no `old(` equality)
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

void look(struct mid *a CERASTES_NOT_INVALIDATING)
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(cerastes_reads(*a));

int use(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct mid m = {NULL, 0};
  look(&m);
  return m.b == NULL ? 1 : 0;
}
