#include <cerastes.h>
#include <stdlib.h>
#include <limits.h>
int main(void) { int n = 0;
#if __ARM_ACLE == 200
n = 1;
#endif
#if __ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__ == 140000
n = 2;
#endif
#if __ENVIRONMENT_OS_VERSION_MIN_REQUIRED__ == 140000
n = 3;
#endif
#if __MAC_OS_X_VERSION_MIN_REQUIRED == 140000
n = 4;
#endif
#if __BIGGEST_ALIGNMENT__ == 8
n = 5;
#endif
#if __ARM_ALIGN_MAX_STACK_PWR == 4
n = 6;
#endif
#if __has_safe_buffers
n = 7;
#endif
#if BOOL_WIDTH == 8
n = 9;
#endif
#if LLONG_WIDTH == 64 && ULLONG_WIDTH == 64
n = 10;
#endif
CERASTES_CHECK(n == 10);
return 0; }
