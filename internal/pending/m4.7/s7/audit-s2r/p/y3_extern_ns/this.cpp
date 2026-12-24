#include <cerastes.h>
#include <stddef.h>
namespace n { [[cerastes::pure]] int peek() { extern int gz; gz = 5; return 0; } }
namespace n { int gz; }
extern "C" void tick()
    CERASTES_ENSURES(true);
int main()
{
    n::gz = 3;
    tick();
    CERASTES_CHECK(n::gz == 3);
    return n::gz == 3 ? 0 : 1;
}
