#ifdef _FORTIFY_SOURCE
#error fortify defined
#endif
#ifdef __OPTIMIZE__
#error optimize defined
#endif
#ifdef __USE_FORTIFY_LEVEL
#error level
#endif
#include <string.h>
#ifdef __USE_FORTIFY_LEVEL
#if __USE_FORTIFY_LEVEL > 0
#error fortify level above 0
#endif
#endif
int f(void){return 0;}
