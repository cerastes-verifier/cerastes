#include <cerastes.h>
#include <sys/queue.h>
struct e { int v; TAILQ_ENTRY(e) link; };
TAILQ_HEAD(eh, e);
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct e x;
    x.v = 1;
    return x.v;
}
