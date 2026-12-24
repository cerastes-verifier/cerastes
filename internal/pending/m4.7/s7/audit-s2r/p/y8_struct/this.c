#include <cerastes.h>
#include <stddef.h>
struct S { int a; };
[[cerastes::pure]] int peek(void) { extern struct S gz; struct S *p = &gz; p->a = 5; return 0; }
struct S gz;
void tick(void)
    CERASTES_ENSURES(true);
int main(void)
{
    gz.a = 3;
    tick();
    CERASTES_CHECK(gz.a == 3);
    return gz.a == 3 ? 0 : 1;
}
