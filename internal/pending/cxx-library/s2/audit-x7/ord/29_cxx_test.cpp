#include <cerastes.h>
#include <climits>
#include <string>
#define TEST_CASE(suite, name) static int suite##_##name()
TEST_CASE(str, size) { return 1; }
TEST_CASE(limits, int_max) { return INT_MAX > 0 ? 1 : 0; }
#define ANON_(a, l) a##l
#define ANON(a, l) ANON_(a, l)
#define SCOPE_GUARD int ANON(guard_, __LINE__) = 0
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    SCOPE_GUARD;
    return 1;
}
