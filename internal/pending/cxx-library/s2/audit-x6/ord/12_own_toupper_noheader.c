#include <cerastes.h>
static int toupper_(int c) CERASTES_ENSURES(r, r == c) { return c; }
struct ops { int tolower; };
int f(struct ops* o)
    CERASTES_REQUIRES(cerastes_owns(*o))
{
    return 1;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
