#include <cerastes.h>
#include <limits.h>
#include <ctype.h>
#define COLORS(X) X(RED, 1) X(GREEN, 2) X(BLUE, INT_MAX)
#define AS_ENUM(n, v) COLOR_##n = v,
enum color { COLORS(AS_ENUM) COLOR_COUNT = 3 };
#define AS_STR(n, v) #n,
static const char* names[] = { COLORS(AS_STR) };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
