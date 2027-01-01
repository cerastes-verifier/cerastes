#include <cerastes.h>
int g = 0;
__attribute__((constructor)) static void init(void)
{
    g = 5;
}
int main(void)
{
    int a[1] = {0};
    return a[g];
}
