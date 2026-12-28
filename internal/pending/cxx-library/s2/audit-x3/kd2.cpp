#include <cerastes.h>
#include <stdnoreturn.h>
#define K(...) (1 __VA_OPT__(+ 1))
#define E(x) K(x)
#define X_noreturn 1
#define X__Noreturn 2
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(X_, noreturn);
}
