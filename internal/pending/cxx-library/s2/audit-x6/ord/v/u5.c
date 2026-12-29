#include <cerastes.h>
#define FN(T, n) T##_##n
#define CALL(f, T) FN(T, f)
int FN(vec, size)(void) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
