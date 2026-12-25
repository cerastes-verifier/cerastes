#include <cerastes.h>
#include <stddef.h>

#define DECLARE_WHERE int *where(void) CERASTES_ENSURES(r, r == &slot)  // <- here
