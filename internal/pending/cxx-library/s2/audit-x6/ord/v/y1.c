#include <cerastes.h>
#define XSTR(a, b) a##_##b
#define LIST(X) X(a) X(b)
#include <string.h>
#define ROW(n) int row_##n;
struct t { LIST(ROW) };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
