#include <cerastes.h>
#define EVAL(...) __VA_ARGS__
#define F(...) + 1
typedef int F;
int f(void) CERASTES_ENSURES(r, r == 1)
{
    EVAL(CERASTES_CHECK(1 == 1); int y = 1;)
    return y;
}
/* a stringized annotation: the text differs */
#define STR(x) #x
#define XSTR(x) STR(x)
int h(void) CERASTES_ENSURES(r, r == 1) { return sizeof(XSTR(CERASTES_CHECK(1))) == 1 ? 2 : 1; }
