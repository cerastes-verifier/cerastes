#include <cerastes.h>
#include <stdlib.h>
#define X_1f 1
#define X_1f32 2
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(X_, __f32(1));
}
