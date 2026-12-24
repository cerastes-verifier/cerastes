#include <cerastes.h>
#pragma STDC FENV_ROUND FE_DOWNWARD
static const int x = (int)(1.1 * 10.0);
int main(void) { CERASTES_CHECK(x == 11); return x == 11 ? 0 : 1; }
