#include <cerastes.h>
#include <stddef.h>
int impl(int *p)
{
    return 1;
}
int main(void)
{
    int *d = NULL;
    {
        int y = 1;
        d = &y;
    }
    int v = impl(d);
    return v - 1;
}
