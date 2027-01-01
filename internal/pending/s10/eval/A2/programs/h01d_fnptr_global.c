#include <cerastes.h>
int g;
typedef void fn_t(void);
void set(void)
{
    g = 5;
}
int main(void)
{
    fn_t *f = set;
    g = 1;
    f();
    CERASTES_CHECK(g == 1);
    return 0;
}
