#include <cerastes.h>
#include <stdint.h>
#include <stdbool.h>
#define FLAGS(F) F(READ, 0) F(WRITE, 1) F(EXEC, 2)
#define DEF_FLAG(n, b) FLAG_##n = 1u << b,
enum { FLAGS(DEF_FLAG) };
#define HAS_FLAG(n) static bool has_##n(unsigned v) { return (v & FLAG_##n) != 0; }
FLAGS(HAS_FLAG)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return has_READ(1u) ? 1 : 1;
}
