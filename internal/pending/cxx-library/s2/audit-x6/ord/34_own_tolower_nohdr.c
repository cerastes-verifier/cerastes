#include <cerastes.h>
static int tolower(int c)
    CERASTES_ENSURES(r, (c >= 65 && c <= 90) ? r == c + 32 : r == c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return tolower('A') == 'a';
}
