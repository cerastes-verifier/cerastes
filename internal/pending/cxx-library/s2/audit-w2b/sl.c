#include <stdlib.h>
#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 1) { return 1; }
int main(void) { return f(); }
