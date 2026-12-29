#include <cerastes.h>
#include <assert.h>
#include <limits.h>
#define EXPECT(cond) do { if (!(cond)) { ok = 0; } } while (0)
#define CASE(n) case CASE_##n: EXPECT(v <= INT_MAX); break
enum { CASE_A, CASE_B };
int f(int v)
    CERASTES_ENSURES(r, r == 1)
{
    int ok = 1;
    switch (v) { CASE(A); CASE(B); default: break; }
    return ok;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
