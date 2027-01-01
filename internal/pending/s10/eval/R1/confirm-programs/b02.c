#include <cerastes.h>
typedef int fi(int) __attribute__((const));
int c = 0;
fi g;
int g(int x)
{
    return x;
}
int main(void)
{
    return g(0);
}
