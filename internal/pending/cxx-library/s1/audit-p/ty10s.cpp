#include <cstring>
#include <cerastes.h>
struct one { char c; };
struct two { char c[2]; };
one pick(unsigned long (*)(const char*) noexcept);
two pick(unsigned long (*)(const char*));
enum { K = sizeof(pick(&std::strlen)) };
int f() CERASTES_ENSURES(r, r == 2)
{
    return K;
}
int main() { return f(); }
