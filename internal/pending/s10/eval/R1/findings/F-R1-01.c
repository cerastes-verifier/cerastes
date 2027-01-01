#include <cerastes.h>
int main(void)
{
    int a[1] = {0};
#ifdef __CERASTES__
    int i = 0;
#else
    int i = 5;
#endif
    return a[i];
}
