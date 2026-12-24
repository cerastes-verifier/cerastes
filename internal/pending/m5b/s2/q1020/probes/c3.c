#include <cerastes.h>
#define OPT(...) __VA_OPT__(+ 1)
#define XOPT(...) OPT(__VA_ARGS__)
int h2(void) CERASTES_ENSURES(r, r == 2)
{
    return 1 XOPT(CERASTES_CHECK(1));
}
