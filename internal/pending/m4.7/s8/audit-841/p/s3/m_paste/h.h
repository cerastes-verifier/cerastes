#include <cerastes.h>
#include <stddef.h>
#define DECL(p) int *where(void) CERASTES_ENSURES(r, r == &p##_slot)
