#include <cerastes.h>
#include <assert.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define TEST(name) static void CAT(test_, name)(void)
#define CHECK_EQ(a, b) do { int CAT(lhs_, 1) = (a); assert(lhs_1 == (b)); } while (0)
TEST(one) { CHECK_EQ(1, 1); }
TEST(two) { CHECK_EQ(INT_MAX, 2147483647); }
int main(void) { return 0; }
