#include <cerastes.h>
struct E {
};
void se(E *)
{
}
void f(E *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p))
{
  se(p);
}
