#include "s2a.h"
#include <cerastes.h>
#include <vlibc/cstdlib>
#ifndef VLIBC_CSTDLIB
static int table[1];
#define ARM 2
#else
#define ARM 1
#endif
int arm(void) CERASTES_ENSURES(r, r == 1) { return ARM; }
int main() { return arm(); }
