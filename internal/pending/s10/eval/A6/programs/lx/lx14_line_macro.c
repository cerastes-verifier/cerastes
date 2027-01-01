#include <cerastes.h>
#define ID(x) x
#define L() __LINE__
int main(void)
{
    int a[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int i = ID(
        __LINE__
    ) - 8;
    int j = L(
    ) - 10;
    int k = \
    __LINE__ - 13;
    CERASTES_CHECK(i == 0 && j == 0 && k == 0);
    return a[i] + a[j] + a[k];
}
