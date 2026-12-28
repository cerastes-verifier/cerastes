#include <cerastes.h>
#include <limits.h>
#undef SCHAR_MAX
#define SCHAR_MAX 5
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CHAR_MAX == 127;
}
