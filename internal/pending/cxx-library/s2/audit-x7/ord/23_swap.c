#include <cerastes.h>
#include <string.h>
#define SWAP(T, a, b) do { T tmp_##a = a; a = b; b = tmp_##a; } while (0)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int x = 2, y = 1;
    SWAP(int, x, y);
    return x;
}
