#include <cerastes.h>
int main(void)
{
    int a[1] = {0};
    CERASTES_CHECK(undeclared_fn(1) == 0 || 1);
    return a[0];
}
