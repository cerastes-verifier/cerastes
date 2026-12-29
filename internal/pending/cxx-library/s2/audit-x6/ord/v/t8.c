#include <cerastes.h>
#define METHOD(T, f) test_##T##f
static int METHOD(list, size)(void) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
