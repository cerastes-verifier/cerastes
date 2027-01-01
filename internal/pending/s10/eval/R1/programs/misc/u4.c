#include <cerastes.h>
#define é 0
int main(void)
{
    int a[1] = {0};
    int i = 5;
#ifdef \u00e9
    i = 0;
#endif
    return a[i];
}
