#include <cerastes.h>
#define FN(T, n) T##_##n
#include <stdbool.h>
int FN(vec, size)(int x) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
