#include <cerastes.h>
/* a macro name that an annotation leaves alone: natively F (1) after the rescan */
#define ID(...) __VA_ARGS__
#define F(...) 7
int h(void) CERASTES_ENSURES(r, r == 3)
{
    int F = 3; int y;
    ID(y = F CERASTES_CHECK(1); (void)0;)
    return y;
}
