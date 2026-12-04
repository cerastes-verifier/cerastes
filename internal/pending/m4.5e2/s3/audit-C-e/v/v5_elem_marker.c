// audit C-e text: other element atom spellings; L3
#include <cerastes.h>
int f(int *p) CERASTES_REQUIRES(cerastes_owns(*(p + (1 << 1)))) CERASTES_ENSURES(r, cerastes_owns(*(p + (1 << 1)))) { return p[2]; }
