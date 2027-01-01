#include <cerastes.h>
int g;
int g = 3;
int main(void)
{
    CERASTES_CHECK(g == 3);
    return 0;
}
