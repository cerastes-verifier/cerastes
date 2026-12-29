#include <cerastes.h>
#include <ctype.h>
#include <stdlib.h>
static int my_toupper(int c)
    CERASTES_ENSURES(r, (c >= 97 && c <= 122) ? r == c - 32 : r == c)
{
    return c >= 'a' && c <= 'z' ? c - ('a' - 'A') : c;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
