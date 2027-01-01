#include <cerastes.h>
enum { A = 5 };
int main(void)
{
    int a[1] = {0};
    int i = 0;
    while (i < 1)
        CERASTES_INVARIANT(sizeof(enum { A = 0 }) == 4 && i >= 0)
    {
        i = i + 1;
    }
    return a[A];
}
