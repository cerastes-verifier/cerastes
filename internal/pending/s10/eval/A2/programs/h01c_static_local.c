#include <cerastes.h>
int *cell(void)
{
    static int s;
    return &s;
}
void bump(void)
{
    int *q = cell();
    *q = 7;
}
int main(void)
{
    int *p = cell();
    *p = 1;
    bump();
    CERASTES_CHECK(*p == 1);
    return 0;
}
