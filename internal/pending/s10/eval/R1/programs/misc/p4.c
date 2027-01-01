#include <cerastes.h>
int main(void)
{
    int n = 5;
    int a[1] = {0};
    {
        CERASTES_GHOST(int n = 0);
        return a[n];
    }
}
