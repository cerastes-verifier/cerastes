#include <cerastes.h>
#define toupper my_toupper
#include <ctype.h>
int my_toupper(int c)
    CERASTES_REQUIRES(c < 100)
    CERASTES_ENSURES(r, r == c + 1)
{
    return c + 1;
}
int main(void)
    CERASTES_ENSURES(r, r == 4)
{
    return toupper(3);
}
