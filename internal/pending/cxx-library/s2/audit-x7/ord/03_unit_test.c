#include <cerastes.h>
#include <stdbool.h>
#include <stdint.h>
#define CONCAT_(a, b) a##b
#define CONCAT(a, b) CONCAT_(a, b)
#define TEST(name) static int CONCAT(test_, name)(void)
#define EXPECT_EQ(a, b) do { if ((a) != (b)) { return __LINE__; } } while (0)
TEST(add) { EXPECT_EQ(1 + 1, 2); return 0; }
TEST(max) { uint8_t x = UINT8_C(255); EXPECT_EQ(x, 255); return 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
