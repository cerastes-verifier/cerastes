#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
inline __attribute__((const)) int one(void) CERASTES_ENSURES(r, r == 1) { return 1; }
int main(void) { return one() == 1 ? 0 : 1; }
