#include <cerastes.h>
/* a plausible logging macro: the annotation is dropped by both, the text beside it is kept by one */
#define SECOND(a, b, ...) b
#define ONE(...) SECOND(__VA_ARGS__, 1, 0)
int h2(void) CERASTES_ENSURES(r, r == 1) { return ONE(); }
int h3(void) CERASTES_ENSURES(r, r == 2)
{
    int x = 1;
#define BLOCK(...) { __VA_ARGS__ __VA_OPT__(x = 2;) }
    BLOCK(CERASTES_CHECK(x == 1);)
    return x;
}
