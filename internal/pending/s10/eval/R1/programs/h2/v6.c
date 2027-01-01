#include <cerastes.h>
int a[];
int main(void)
{
    {
        extern int a[5];
    }
    return a[4];
}
int a[2];
