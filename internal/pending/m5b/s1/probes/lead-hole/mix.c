#include <cerastes.h>
extern int g;
void aa(void) CERASTES_REQUIRES(g > 0);
CERASTES_REQUIRES(g > 0) void aa(void), bb(void);
void caller_bb(void)
{
    g = 0;
    bb();
}
