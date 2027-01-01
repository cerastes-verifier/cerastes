#include <cerastes.h>
int main(void)
{
    int a[2] = {0, 0};
    int i = __COUNTER__;
    int j = __COUNTER__;
    return a[i] + a[j];
}
