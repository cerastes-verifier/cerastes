#include <cerastes.h>
struct pair { int a; int b; };
extern "C" {
const int *get(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_reads(*r));
}
pair *where()
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r))
{
    static pair s;
    return &s;
}
void use()
{
    const int *r = get();
    pair *q = where();
    int v = *r;
    q->b = v;
    q->b = 3;
    CERASTES_CHECK(&q->b != r);
}
