#include <cerastes.h>
#define CAT(a, b) a##b
int x\u00e9 = 0;
int main(void)
{
    int xé = 5;
    int a[1] = {0};
    return a[CAT(x, \u00e9)];
}
