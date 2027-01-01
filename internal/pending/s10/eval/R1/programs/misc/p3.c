#include <cerastes.h>
struct s { int x; };
int main(void)
{
    int a[5] = {0, 0, 0, 0, 0};
    CERASTES_CHECK(sizeof(struct s { char c; }) == 1);
    return a[sizeof(struct s)];
}
