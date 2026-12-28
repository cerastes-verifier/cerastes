#include <stdlib.h>
int main(void)
{
    int a[1] = {0};
#ifdef unreachable
    return a[0];
#else
    return a[1];
#endif
}
