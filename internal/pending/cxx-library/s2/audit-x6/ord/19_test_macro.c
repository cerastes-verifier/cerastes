#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define TEST(name) static int test_##name(void) CERASTES_ENSURES(r, r == 1)
#define EXPECT_EQ(a, b) assert((a) == (b))
TEST(limits)
{
    EXPECT_EQ(CHAR_BIT, 8);
    EXPECT_EQ(INT_MAX, 2147483647);
    return 1;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return test_limits();
}
