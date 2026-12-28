#include <cerastes.h>
#include <stdlib.h>
#ifdef _SIZE_T_DEFINED
int main(void) CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int main(void) CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
