#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
template <int N> constexpr int len(const char (&)[N]) { return N; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return len(XS(SHRT_MAX)) == 6;
}
