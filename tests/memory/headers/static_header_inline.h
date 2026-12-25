#include <cerastes.h>
#include <stddef.h>

static int counter;

static inline void bump_own(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter < 100)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1)
{
  counter = counter + 1;
}
