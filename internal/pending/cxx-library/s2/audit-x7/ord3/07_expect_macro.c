#include <cerastes.h>
#include <limits.h>
static int fails;
#define EXPECT_OP(op, a, b) ((a) op (b))
#define EXPECT_EQ(a, b) EXPECT_OP(==, a, b)
#define TEST(s, n) static int s##_##n(void)
TEST(limits, max) { return EXPECT_EQ(INT_MAX, INT_MAX); }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
