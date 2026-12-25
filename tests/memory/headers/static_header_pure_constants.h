#include <cerastes.h>
#include <stddef.h>

enum { LIMIT = 10 };
static const int lowest = 0;

CERASTES_PURE static bool in_range(int x)
{
  return lowest <= x && x <= LIMIT;
}

int measure(void)
    CERASTES_ENSURES(r, in_range(r));
