#include <cerastes.h>
#include <stddef.h>
[[cerastes::lemma]] void peek2(int *(*f)(void)) { }
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
[[cerastes::lemma]] void peek(int k) CERASTES_REQUIRES(k == 1) { peek2(slot); }
int main(void)
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
