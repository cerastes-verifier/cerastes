// audit C-e text: an element atom with an offset the checker cannot compute; L3
#include <cerastes.h>
int f(int *p) CERASTES_REQUIRES(cerastes_owns(p[1 << 1])) CERASTES_ENSURES(r, cerastes_owns(p[1 << 1])) { return p[2]; }
