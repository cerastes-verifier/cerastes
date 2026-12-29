#include <cerastes.h>
#define METHOD(T, f) T##_##f
static int METHOD(list, size)(void) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
