// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_ni_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: `m.b` is NULL after `look`, so `r == 0` is false
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the frame tie) and record 0058 item 2 (the marker's implicit ties), before any run on the new binary: postcondition at the return of `use`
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
    CERASTES_ENSURES(r, r == 0)
{
  struct mid m = {NULL, 0};
  look(&m);
  return m.b == NULL ? 1 : 0;  // <- here
}
