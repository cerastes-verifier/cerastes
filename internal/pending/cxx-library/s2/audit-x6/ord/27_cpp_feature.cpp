#include <cerastes.h>
#include <climits>
#include <version>
#if __cpp_constexpr >= 201304L
#define CX constexpr
#else
#define CX
#endif
#if defined(__cpp_concepts) && __cpp_concepts >= 201907L
#define HAS_CONCEPTS 1
#endif
inline int one() CERASTES_ENSURES(r, r == 1) { return HAS_CONCEPTS; }
int main()
    CERASTES_ENSURES(r, r == 1)
{
    return one();
}
