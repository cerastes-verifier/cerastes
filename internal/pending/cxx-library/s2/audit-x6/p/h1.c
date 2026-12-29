#include <cerastes.h>
#include <arpa/inet.h>
#include <ctype.h>
#include <libintl.h>
#define COUNT_(a, b, c, d, n, ...) n
#define COUNT(...) COUNT_(__VA_ARGS__, 4, 3, 2, 1, 0)
#define SECOND(a, b, ...) b
#define CHECK(...) SECOND(__VA_ARGS__, 1, 0)
#define __bswap_16(x) 0, 2
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CHECK(htons(3));
}
