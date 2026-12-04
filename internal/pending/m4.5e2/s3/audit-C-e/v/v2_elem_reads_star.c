// audit C-e text: reads(*(p + c)); L3
#include <cerastes.h>
int f(const int *p) CERASTES_REQUIRES(cerastes_reads(*(p + (1 << 1)))) CERASTES_ENSURES(r, cerastes_reads(*(p + (1 << 1)))) { return p[2]; }
