#include <cerastes.h>
#include <stddef.h>
static int slot;
static inline void peek(void) { int *where(void) CERASTES_ENSURES(r, r == &slot); (void)where; }
