#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
struct one *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    return &(static struct one){0};
}
