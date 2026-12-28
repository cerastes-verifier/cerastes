#include <stddef.h>
#include <cerastes.h>
namespace app { struct nullptr_t { char a[100]; }; }
using namespace app;
int f() CERASTES_ENSURES(r, r == 100)
{
    return sizeof(::nullptr_t);
}
int main() { return f(); }
