#include <cerastes.h>
#include <ctype.h>
#undef toupper
static int my(int c) CERASTES_ENSURES(r, r == 1) { return 1; }
#define toupper(c) my(c)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return toupper(3);
}
