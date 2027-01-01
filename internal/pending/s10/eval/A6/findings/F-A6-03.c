#include <cerastes.h>
#include <stddef.h>
int main(void)
{
    int a[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned long n = sizeof(max_align_t);
    if (n < 64UL)
    {
        return a[n];
    }
    return 0;
}
