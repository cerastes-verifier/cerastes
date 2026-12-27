#include <cerastes.h>
#include <stddef.h>

struct hcfg {
  int limit;
  int step[2];
  bool on;
};

static const struct hcfg hcfg = {4, {1, 2}, true};

int above(const int *p)
    CERASTES_REQUIRES(p == &hcfg.limit)  // <- here
    CERASTES_ENSURES(r, r == 0);
