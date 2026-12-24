#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
inline int one(void) CERASTES_ENSURES(r, r == 1) { return 1; }
int main(void) { return 0; }
