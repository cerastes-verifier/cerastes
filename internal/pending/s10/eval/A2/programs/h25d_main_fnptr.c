#include <cerastes.h>
#include <stddef.h>
static int g = 0;
typedef int m_t(void);
int main(void)
{
    if (g == 1)
    {
        g = 5;
        return 0;
    }
    g = 1;
    m_t *f = main;
    if (f != NULL)
    {
        f();
    }
    CERASTES_CHECK(g == 1);
    return 0;
}
