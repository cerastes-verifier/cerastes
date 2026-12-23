// For a session with a cerastes build at the pin (not run here): this should NOT verify (native clang++/g++: b is false);
// the pin's front end folds b to 1, so cerastes would verify it if it accepts the program.
#include <cerastes.h>
struct S { int m; int a[2]; };
int f()
{
    bool b = __is_same(decltype((S{1, {2, 3}}.a[1])), int &);
    CERASTES_CHECK(b);
    return b;
}
