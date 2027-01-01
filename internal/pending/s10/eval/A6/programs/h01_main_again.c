#include <cerastes.h>
int g = 0;
int main(void)
{
    if (g == 0)
    {
        g = 1;
        return main();
    }
    int a[1] = {0};
    int i = 5;
    return a[i];
}
