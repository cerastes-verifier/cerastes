#include <cerastes.h>
#include <limits.h>
#define CONCAT_(a, b) a##b
#define CONCAT(a, b) CONCAT_(a, b)
#define STATIC_CHECK(c) typedef char CONCAT(check_, 7)[(c) ? 1 : -1]
STATIC_CHECK(INT_MAX > 100);
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
