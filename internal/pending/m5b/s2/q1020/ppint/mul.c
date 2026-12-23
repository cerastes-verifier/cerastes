#if 'a' * 'a' * 'a' * 'a' * 'a' != 8587340257
#define R 2
#else
#define R 1
#endif
int f(void)
    [[cerastes::ensures(r, r == 2)]]
{
    return R;
}
#ifdef NATIVE
#include <stdio.h>
int main(void) { printf("%d\n", f()); return 0; }
#endif
