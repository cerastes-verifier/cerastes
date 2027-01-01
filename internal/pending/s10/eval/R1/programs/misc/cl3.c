#include <cerastes.h>
int main(void)
{
    int *p = (int[]){1, 2, 3};
    int r = p[1];
    return r - 2;
}
