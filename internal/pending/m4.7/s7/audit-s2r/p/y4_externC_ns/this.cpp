#include <cerastes.h>
#include <stddef.h>
namespace a { extern "C" int gz; }
[[cerastes::pure]] int peek() { a::gz = 5; return 0; }
extern "C" { int gz; }
extern "C" void tick()
    CERASTES_ENSURES(true);
int main()
{
    gz = 3;
    tick();
    CERASTES_CHECK(gz == 3);
    return gz == 3 ? 0 : 1;
}
