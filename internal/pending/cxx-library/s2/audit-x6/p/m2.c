#include <cerastes.h>
#include <ctype.h>
#define A(...) __VA_ARGS__
#define B A(defined A((toupper)))
#if A(defined(toupper))
#define R 2
#else
#define R 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return R;
}
