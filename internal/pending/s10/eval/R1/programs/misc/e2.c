#include <cerastes.h>
int main(void)
{
    int a[1] = {0};
#if 0
    int i = 1;
#elifndef NOT_DEFINED_ANYWHERE
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
