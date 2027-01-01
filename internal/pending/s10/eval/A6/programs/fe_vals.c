#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
int main(void)
{
    int a = 0;
#if __BOOL_WIDTH__ == 8
    a = 1;
#endif
#if __ARM_ACLE == 202420
    a = 2;
#endif
#if __ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__ == 270200
    a = 3;
#endif
#if __MAC_OS_X_VERSION_MIN_REQUIRED == 270200
    a = 4;
#endif
#if __ENVIRONMENT_OS_VERSION_MIN_REQUIRED__ == 270200
    a = 5;
#endif
#if __ARM_FEATURE_SM3
    a = 6;
#endif
#ifdef __INT8_C
    a = 7;
#endif
#ifdef __ARM_FEATURE_BTI
    a = 8;
#endif
#if __ARM_ALIGN_MAX_STACK_PWR == 4
    a = 9;
#endif
#if __has_safe_buffers
    a = 10;
#endif
#if __GXX_ABI_VERSION == 1002
    a = 11;
#endif
#if __GNUC_PATCHLEVEL__ == 1
    a = 12;
#endif
    return a;
}
