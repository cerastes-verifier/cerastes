#include <cerastes.h>
#include <assert.h>
#define X_static_assert 1
#define X__Static_assert 2
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
    return CAT(X_, static_assert);
}
