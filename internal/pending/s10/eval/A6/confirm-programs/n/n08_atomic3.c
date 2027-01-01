#include <cerastes.h>
struct at3 { char a[3]; };
int main(void)
{
    int a[5] = {0, 0, 0, 0, 0};
    unsigned long n = 7UL - sizeof(_Atomic(struct at3));
    if (n < 64UL)
    {
        return a[n + 1UL];
    }
    return 0;
}
