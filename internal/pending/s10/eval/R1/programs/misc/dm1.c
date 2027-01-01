#include <cerastes.h>
int main(void)
{
    int a[3] = {0, 0, 0};
#ifdef Y
    int i = 0;
#else
    int i = 5;
#endif
    return a[i] + X;
}
