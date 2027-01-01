#include <cerastes.h>
struct s { char a; int : 0; char b; };
int main(void)
{
    int a[6] = {0, 0, 0, 0, 0, 0};
    unsigned long n = sizeof(struct s);
    if (n < 64UL)
    {
        return a[n];
    }
    return 0;
}
