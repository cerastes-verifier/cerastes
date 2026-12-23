// LOOK (cerastes verify, pin vs merged): b85cc47537 (constant evaluator control transfers): at the pin EDG computes wrong values for a for-loop entered through a case label (L1 gives 9, C++ says 5).  cerastes takes EDG's values (record 0024): at the pin `check(k == 9)` must not verify; if it does, that is the hole the merge closes.
#include <cerastes.h>
constexpr int f(int k)
{
    bool b = false;
    int z = 0;
    switch (k) {
        for (; b;) {
            return 5;
        case 1:
            b = true;
            z = 9;
        }
        return z;
    }
    return -1;
}
int g()
{
    constexpr int k = f(1);
    CERASTES_CHECK(k == 9);       // L1
    return k;
}
