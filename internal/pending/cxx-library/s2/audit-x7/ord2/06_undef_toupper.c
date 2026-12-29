#include <cerastes.h>
#include <ctype.h>
#undef isdigit
#undef tolower
static int my_isdigit(int c) CERASTES_ENSURES(r, r == (c >= '0' && c <= '9')) { return c >= '0' && c <= '9'; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return my_isdigit('3');
}
