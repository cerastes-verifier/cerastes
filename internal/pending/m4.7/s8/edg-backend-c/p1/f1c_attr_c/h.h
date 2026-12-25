#include <cerastes.h>
#include <stddef.h>
#define DECL_WHERE int *where(void) [[cerastes::ensures(r, r == &slot)]]
