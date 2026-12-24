#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] _Bool pos(int i, int n) { return i < 0 || i >= n || n > 0; }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(cerastes_forall(&pos, x));
    return x - 3;
}
