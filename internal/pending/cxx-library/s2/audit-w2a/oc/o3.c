#include <stdlib.h>
#include "annot.h"
int h(int x) CERASTES_REQUIRES(0 <= x && x < 10) CERASTES_ENSURES(r, r == x) { return x; }
int main(void) { return 0; }
