#include <cerastes.h>
#include <immintrin.h>
#define UN(...) __VA_ARGS__
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define DROP(x) CAT(1, UN x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return DROP(_MM_FROUND_CEIL) == (10 | 2);
}
