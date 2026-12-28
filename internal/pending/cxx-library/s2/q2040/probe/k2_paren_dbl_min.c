#include <cerastes.h>
#include <float.h>
#define IS_P(...) ~, 1
#define SECOND(a, b, ...) b
#define CHECK(...) SECOND(__VA_ARGS__, 0, 0)
#define PAREN(x) CHECK(IS_P x)
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
    return PAREN(DBL_MIN);
}
