#include <cerastes.h>
#include <stdarg.h>
#ifdef __STDC_VERSION_STDARG_H__
int main(void) CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int main(void) CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
