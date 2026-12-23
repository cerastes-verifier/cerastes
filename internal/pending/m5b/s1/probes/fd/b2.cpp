#include <cerastes.h>
#include <type_traits>
struct S { int m; int a[2]; };
int f()
{
    bool b = std::is_same_v<decltype((S{1, {2, 3}}.a[1])), int &>;
    CERASTES_CHECK(b);
    return b;
}
