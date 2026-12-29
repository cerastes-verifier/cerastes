#include <cerastes.h>
#include <arpa/inet.h>
#define SECOND(a, b, ...) b
#define CHECK(...) SECOND(__VA_ARGS__, 1, 0)
#define PROBE(...) 0, 2
#include <ctype.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CHECK(PROBE toupper(3));
}
