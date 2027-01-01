#include <cerastes.h>
#include <stddef.h>
struct M { char c; max_align_t m; };
int main(void)
{
    int a[17] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned long n = sizeof(struct M);
    if (n < 64UL)
    {
        return a[n];
    }
    return 0;
}
