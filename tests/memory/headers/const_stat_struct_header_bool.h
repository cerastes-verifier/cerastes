#include <cerastes.h>
#include <stddef.h>

struct hcfg {
  int limit;
  int step[2];
  bool on;
};

static const struct hcfg hcfg = {4, {1, 2}, true};

int measure(void)
    CERASTES_ENSURES(r, hcfg.on || r == 0);  // <- here
