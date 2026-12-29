#include <cerastes.h>
#include <stddef.h>
#define PRIV(name) __##name
static int PRIV(resize)(void) CERASTES_ENSURES(r, r == 1) { return 1; }
static int PRIV(step)(size_t n) CERASTES_ENSURES(r, r == 1) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return PRIV(resize)();
}
