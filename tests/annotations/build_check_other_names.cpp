// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read` stays: a `#define`, `#undef`, `push_macro` and `pop_macro` of a name that the line's expansion does not read (the names of its parameters among them), and a group that names `__CERASTES__` that is closed before the line or opens after it.
#include <cstddef>
#include <cerastes.h>
#define OWN_LIMIT 100
#pragma push_macro("OWN_LIMIT")
#pragma pop_macro("OWN_LIMIT")
#undef OWN_LIMIT
#undef NDEBUG
// the names of the parameters of the line's macros are the program's own
#define name 1
#define value 2
#define library 3
#define x 4
// nor are the words of the line's message names that it reads
#define program 5
#define with 6
#define without 7
#define verified 8
#ifdef __CERASTES__
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#ifdef __CERASTES__
#endif
int f(int n)
    CERASTES_REQUIRES(n >= 0 && n < 100)
    CERASTES_ENSURES(r, r == n + 1)
{
    return n + 1;
}
int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 2 ? 0 : 1; }
