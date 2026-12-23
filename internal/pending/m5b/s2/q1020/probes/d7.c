#include <cerastes.h>
/* the loop annotation between a macro name and a parenthesis */
#define ID(...) __VA_ARGS__
#define F(...) ;
int h(void) CERASTES_ENSURES(r, r == 1)
{
    int x = 0;
    ID(do CERASTES_INVARIANT(x >= 0) CERASTES_DECREASES(1 - x) (void)(x = 1); while (x < 1);)
    return x;
}
