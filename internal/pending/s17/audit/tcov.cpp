#include <cerastes.h>
// the last call is a tail call: at -O2 the program without the opt-in runs in constant stack
int down(const int n, const int acc)
    CERASTES_REQUIRES(0 <= n && n <= 100000000 && 0 <= acc && acc <= 100000000 && n + acc <= 100000000)
    CERASTES_ENSURES(r, r == n + acc)
    CERASTES_DECREASES(n)
{
    if (n == 0) {
        return acc;
    }
    return down(n - 1, acc + 1);
}
int main()
{
    return down(1000000, 0) == 1000000 ? 0 : 1;
}
