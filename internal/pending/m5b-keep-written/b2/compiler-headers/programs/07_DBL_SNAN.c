#include <cerastes.h>
#include <float.h>
#ifdef DBL_SNAN
int main(void) CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int main(void) CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
