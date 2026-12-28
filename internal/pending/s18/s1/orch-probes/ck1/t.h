#include <cerastes.h>
static const int t[] = {
#include "table.inc"
};
int first(void) CERASTES_ENSURES(r, r == 1);
