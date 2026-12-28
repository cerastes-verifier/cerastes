#include <cerastes.h>
#include <stdbool.h>
#ifdef _STDBOOL_H
int main(void) CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int main(void) CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
