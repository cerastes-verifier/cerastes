#include <cerastes.h>
extern int g;
void aa(void) CERASTES_REQUIRES(g > 0);
void bb(void) CERASTES_REQUIRES(g > 0);
void caller_bb(void)
{
    g = 0;
    bb();
}
