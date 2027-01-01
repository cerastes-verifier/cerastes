#include <cerastes.h>
static int g = 0;
static int depth = 0;
int main(void);
void again(void)
{
    main();
}
int main(void)
{
    if (g == 1)
    {
        g = 5;
        return 0;
    }
    g = 1;
    again();
    CERASTES_CHECK(g == 1);
    return 0;
}
