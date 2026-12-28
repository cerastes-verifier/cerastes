#include <cerastes.h>
#include "hm.h"
int use(void) CERASTES_ENSURES(r, r == 3);
int use(void) { return cap(); }
int main(void) { int k = use(); return k == 3 ? 0 : 1; }
