#include <cerastes.h>
#include <AvailabilityMacros.h>
int main(void)
{
    int a[1] = {0};
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 150000
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
