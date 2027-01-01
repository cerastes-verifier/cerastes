#include <cerastes.h>
static int g = 0;
int main(void)
{
    if (g == 1)
    {
        g = 5;
        return 0;
    }
    g = 1;
    main();
    CERASTES_CHECK(g == 1);
    return 0;
}
