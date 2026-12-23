#include <cerastes.h>
#define PICK(a, b, n, ...) n
#define COUNT(...) PICK(__VA_ARGS__, 2, 1, 0)
#define XCOUNT(...) COUNT(__VA_ARGS__)
#define EMPTY(...) __VA_OPT__(1)
#define XEMPTY(...) EMPTY(__VA_ARGS__)
int h(void) CERASTES_ENSURES(r, r == 1)
{
    int k = 0 XEMPTY(CERASTES_CHECK(1)) ;
    return k;
}
int h2(void) CERASTES_ENSURES(r, r == 11)
{
    return 1 XEMPTY(CERASTES_CHECK(1));
}
