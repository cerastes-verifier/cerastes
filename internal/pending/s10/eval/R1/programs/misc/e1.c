#include <cerastes.h>
#define Y 1
int main(void)
{
    int a[1] = {0};
#if 0
    int i = 1;
#elifdef Y
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
