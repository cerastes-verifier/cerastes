#include <cerastes.h>
#include <stddef.h>

struct hrow {
  int lo;
  int hi;
};

static const struct hrow htab[2] = {{1, 2}, {3, 4}};

int above(const int *p)
    CERASTES_REQUIRES(p == &htab[1].lo)  // <- here
    CERASTES_ENSURES(r, r == 0);
