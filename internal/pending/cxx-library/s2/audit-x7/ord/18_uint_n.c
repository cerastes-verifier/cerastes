#include <cerastes.h>
#include <stdint.h>
#define UINT_T(n) uint##n##_t
#define UMAX(n) UINT##n##_MAX
#define LOAD(n) static UINT_T(n) load##n(UINT_T(n) x) CERASTES_ENSURES(r, r <= UMAX(n)) { return x; }
LOAD(8)
LOAD(16)
LOAD(32)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return load8(1) <= 255;
}
