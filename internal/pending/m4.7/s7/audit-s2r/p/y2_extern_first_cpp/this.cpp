#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] int peek() { extern int gz; gz = 5; return 0; }
int gz;
extern "C" void tick()
    CERASTES_ENSURES(true);
int main()
{
    gz = 3;
    tick();
    CERASTES_CHECK(gz == 3);
    return gz == 3 ? 0 : 1;
}
