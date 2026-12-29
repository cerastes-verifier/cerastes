#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#define TYPE_MAX(T) T##_LIMIT
#define int_LIMIT INT_MAX
#define short_LIMIT SHRT_MAX
#define ADD_OK(T, a, b) ((a) <= TYPE_MAX(T) - (b))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return ADD_OK(int, 3, 4) && ADD_OK(short, 3, 4);
}
