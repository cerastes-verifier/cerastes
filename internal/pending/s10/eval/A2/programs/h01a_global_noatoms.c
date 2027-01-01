#include <cerastes.h>
int g;
void set(void)
{
    g = 5;
}
int main(void)
{
    g = 1;
    set();
    CERASTES_CHECK(g == 1);
    return 0;
}
