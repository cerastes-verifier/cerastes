#include <cerastes.h>
#include <stddef.h>
#define TEST(suite, name) static int test_##suite##_##name(void)
TEST(list, empty) { size_t n = 0; return n == 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
