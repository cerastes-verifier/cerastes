#include <cerastes.h>
#include <limits.h>
#define MAX_OF(T) T##_MAX
#define CONCAT_(a, b) a##b
#define CONCAT(a, b) CONCAT_(a, b)
#define MAX_OF2(T) CONCAT(T, _MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return MAX_OF(INT) == 2147483647 && MAX_OF2(SHRT) == 32767;
}
