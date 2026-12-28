#include <cerastes.h>
#include <math.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define X_1 1
#define X_1f64 2
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(X_, __f64(1));
}
