#include <cerastes.h>
#include <string.h>
int main(void)
{
    int a[1] = {0};
#ifdef __STDC_WANT_LIB_EXT1__
    int i = 0;
#else
    int i = 5;
#endif
    return a[i];
}
