#include <cerastes.h>
#include <stdint.h>
#include <stddef.h>
typedef struct { size_t len; } vec_int;
#define VEC_FN(T, name) vec_##T##_##name
static size_t VEC_FN(int, len)(size_t n) { return n; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
