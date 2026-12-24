#include <cerastes.h>
#include <stddef.h>
#include <coroutine>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct T { struct promise_type { T get_return_object() { return {}; } std::suspend_never initial_suspend() { return {}; } std::suspend_never final_suspend() noexcept { return {}; } void return_void() { gx = 5; } void unhandled_exception() {} }; int z; };
[[cerastes::pure]] T peek() { co_return; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
