#include <cerastes.h>
int g = 0;
static int bump(void)
{
    g = 5;
    return 1;
}
int h = bump();
int main(void)
{
    int a[1] = {0};
    return a[g];
}
