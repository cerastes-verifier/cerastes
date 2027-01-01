#include <cerastes.h>
int main(void)
{
    int a[1] = {0};
#if TARGET_OS_MAC
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
