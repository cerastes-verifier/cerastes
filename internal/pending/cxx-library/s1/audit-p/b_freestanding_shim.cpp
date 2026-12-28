#include <version>
#undef _GLIBCXX_HOSTED
#undef _GLIBCXX_USE_C99_STDLIB
#include <stdlib.h>
#include <cerastes.h>
namespace fb
{
long labs(long) CERASTES_ENSURES(r, r == 2)
{
    return 2L;
}
} // namespace fb
using namespace fb;
long f() CERASTES_ENSURES(r, r == 1)
{
    return ::labs(1L);
}
int main() { return static_cast<int>(f()); }
