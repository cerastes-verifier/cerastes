#include <cerastes.h>
#include <string.h>
#define REG(base, n) base##_##n
enum { REG(uart, tx) = 1, REG(uart, rx) = 2 };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
