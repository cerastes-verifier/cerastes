#include <cerastes.h>
int g[8]; void k(int i) CERASTES_REQUIRES(0 <= i) { CERASTES_CHECK(&g[1] < &g[2] && 0 <= i); }
