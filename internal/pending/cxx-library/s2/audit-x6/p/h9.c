#include <cerastes.h>
#include <stdatomic.h>
#define SECOND(a, b, ...) b
#define CHECK_(...) SECOND(__VA_ARGS__, 1, 0)
#define CHECK(...) CHECK_(__VA_ARGS__)
#define PROBE(...) 0, 2
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CHECK(PROBE atomic_fetch_add);
}
