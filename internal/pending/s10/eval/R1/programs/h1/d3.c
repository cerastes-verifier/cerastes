#include <cerastes.h>
int g = 1;
int main(void)
{
    int g = 5;
    {
        extern int g;
        int a[2] = {0, 0};
        return a[g];
    }
}
