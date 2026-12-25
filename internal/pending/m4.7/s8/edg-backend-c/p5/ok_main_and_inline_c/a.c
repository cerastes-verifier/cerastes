#include "h.h"
int main(void) CERASTES_ENSURES(r, r == 0 && slot == 0) { slot = 0; reset(); return 0; }
