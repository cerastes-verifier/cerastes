#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>
#define VEC_MAX(T) (SIZE_MAX / sizeof(T))
#define VEC_LEN_OK(name, n) (name##_len < (n) && (n) <= UINT32_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    size_t v_len = 3;
    return VEC_LEN_OK(v, 4) && v_len < VEC_MAX(int);
}
