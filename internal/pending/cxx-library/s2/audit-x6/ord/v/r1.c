#include <cerastes.h>
#define LIST(X) X(red) X(blue)
#define ROW(n) int row_##n;
#define GET(T, n) T##_##n
struct t { LIST(ROW) };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
