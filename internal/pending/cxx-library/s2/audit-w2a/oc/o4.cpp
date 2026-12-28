#include "annot.h"
#include <stdlib.h>
#include <string>
int h(int x) CERASTES_REQUIRES(0 <= x && x < 10) CERASTES_ENSURES(r, r == x) { return x; }
int main() { return 0; }
