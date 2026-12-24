#include <cerastes.h>
#include <stddef.h>
enum class E { a, b };
[[cerastes::pure]] bool ok(E e) { return e == E::a; }
int main()
{
    int x = 3;
    CERASTES_CHECK(ok(E::a));
    return x - 3;
}
