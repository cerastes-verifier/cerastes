#include <stdio.h>
int main(void)
{
    const int *p = (const int[]){1, 2, 3};
    int *w = (int *)p;
    w[1] = 7;
    printf("%d\n", p[1]);
    return 0;
}
