#include <cerastes.h>
int main(void)
{
    int a[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int n = __BIGGEST_ALIGNMENT__;
    return a[n];
}
