#include <cerastes.h>
#include <stddef.h>
int *gp;
void w(void)
{
    if (gp != NULL)
    {
        *gp = 5;
    }
}
int main(void)
{
    int x = 1;
    gp = &x;
    w();
    CERASTES_CHECK(x == 1);
    gp = NULL;
    return 0;
}
