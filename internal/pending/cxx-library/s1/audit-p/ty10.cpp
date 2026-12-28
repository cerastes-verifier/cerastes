#include <cstdlib>
#include <cerastes.h>
struct one { char c; };
struct two { char c[2]; };
one pick(long (*)(long) noexcept);
two pick(long (*)(long));
enum { K = sizeof(pick(&std::labs)) };
int f() CERASTES_ENSURES(r, r == 2)
{
    return K;
}
int main() { return f(); }
