#include <cerastes.h>
#include <stdlib.h>
#define TEST(suite, name) static int suite##_##name(void)
TEST(list, empty) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
