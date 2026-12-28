#include <cerastes.h>
#include <arpa/inet.h>
static int add1(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{ return x + 1; }
int main(void)
    CERASTES_ENSURES(r, r == 4)
{
    int (*htons)(int) = add1;
    return htons(3);
}
