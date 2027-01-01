#include <cerastes.h>
typedef int fi(int *) __attribute__((nonnull));
fi g;
int g(int *p)
{
    if (p == 0)
    {
        return 1;
    }
    return 0;
}
int main(void)
{
    int a[2] = {0, 0};
    return a[g(0)];
}
