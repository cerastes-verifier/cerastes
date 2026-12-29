#include <cerastes.h>
#define EXPECT(n) check_##n
#define NAME(m, n) m##_##n##_test
 int f(int x) { return x; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
