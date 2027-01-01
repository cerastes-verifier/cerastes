#include <cerastes.h>
#include <string.h>
int main(void)
{
    int a[1] = {0};
#ifndef memcpy
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
