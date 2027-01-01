#include <stdio.h>
static int g(const int *p) { int *w = (int *)p; w[0] = 9; return p[0]; }
int main(void)
{
    printf("%d\n", g(&(const int){5}));
    printf("%d\n", g((const int[]){1, 2}));
    return 0;
}
