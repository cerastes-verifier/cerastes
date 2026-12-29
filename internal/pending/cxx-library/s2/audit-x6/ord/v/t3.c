#include <cerastes.h>
#define METHOD(f, name) f##_##name
static int METHOD(list, size)(void) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
