#include <cerastes.h>
#include <limits.h>
#define SHRT_MIN (-SHRT_MAX - 1)
#define USHRT_MAX (__SHRT_MAX__ * 2 + 1)
#define C2(a, b) a##b
#define UN(...) __VA_ARGS__
#define CAT(a, b) C2(a, b)
#define DR(x) CAT(1, UN x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return DR(USHRT_MAX) > 65536;
}
