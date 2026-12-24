#include <cerastes.h>
/* no nested macro: the variadic argument of the user's own macro is expanded before __VA_OPT__ is decided */
#define OPT(...) __VA_OPT__(+ 1)
int h2(void) CERASTES_ENSURES(r, r == 2)
{
    return 1 OPT(CERASTES_CHECK(1));
}
