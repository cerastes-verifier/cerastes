#include <cerastes.h>
#include <limits.h>
int main(void)
{
    int a[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int i = 8 - BOOL_WIDTH;
    CERASTES_CHECK(i == 0);
    return a[i];
}
