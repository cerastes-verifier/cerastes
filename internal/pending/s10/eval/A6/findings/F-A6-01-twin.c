#include <cerastes.h>
int main(void)
{
    int a[1] = {0};
#ifndef __STRICT_ANSI__
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
