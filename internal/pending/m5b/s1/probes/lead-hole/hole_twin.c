#include <cerastes.h>
int g;
void bb(void) CERASTES_REQUIRES(g > 0) CERASTES_ENSURES(1);
void caller_bb(void)
{
    g = 0;
    bb();
}
