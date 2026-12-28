#include <cerastes.h>
#include <stddef.h>

struct hrow {
  int lo;
  int hi;
};

static const struct hrow htab[2] = {{1, 2}, {3, 4}};

int measure(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);
