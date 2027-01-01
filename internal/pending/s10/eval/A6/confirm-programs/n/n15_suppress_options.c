#include <cerastes.h>
#pragma diag_suppress 161
#pragma options align=packed
struct s { char c; int v; };
#pragma options align=reset
int main(void)
{
    int a[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned long n = 13UL - sizeof(struct s);
    return n < 20UL ? a[n + 3UL] : 0;
}
