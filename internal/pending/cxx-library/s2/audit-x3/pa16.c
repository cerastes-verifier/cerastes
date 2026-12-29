#include <cerastes.h>
#include <limits.h>
#define FST(a, ...) a
#define SND(a, b, ...) b
#define PROBE(...) ~, 1
#define Z1 0
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
