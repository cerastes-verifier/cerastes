#include <cerastes.h>
#include <limits.h>
#define CONFIG_FOO 1
#define PLACEHOLDER_1 0,
#define SECOND_(a, b, ...) b
#define SECOND(...) SECOND_(__VA_ARGS__)
#define IS_ENABLED__(x) SECOND(x 1, 0, 0)
#define IS_ENABLED_(v) IS_ENABLED__(PLACEHOLDER_##v)
#define IS_ENABLED(o) IS_ENABLED_(o)
#define LIMIT_IF(o) (IS_ENABLED(o) ? 10 : INT_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return IS_ENABLED(CONFIG_FOO);
}
