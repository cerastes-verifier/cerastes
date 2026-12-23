#include <cerastes.h>
int g;
void aa(void) CERASTES_REQUIRES(g > 0);
[[cerastes::pure]] CERASTES_REQUIRES(g > 0) [[deprecated]] void aa(void), bb(void), cc(void) CERASTES_ENSURES(1), aa(void);
