#include <cerastes.h>
int g;
void aa(void) CERASTES_REQUIRES(g > 0);
void caller_bb(void)
{
    CERASTES_REQUIRES(g > 0) void aa(void), bb(void) CERASTES_ENSURES(1);
    g = 0;
    bb();
}
