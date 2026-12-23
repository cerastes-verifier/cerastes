#include <cerastes.h>
struct S { int m; int a[2]; };
int g() [[cerastes::ensures(r, r == 1)]];
int g()
{
    if constexpr (__is_lvalue_reference(decltype((S{1, {2, 3}}.a[1]))))
    {
        return 1;
    }
    return 0;
}
