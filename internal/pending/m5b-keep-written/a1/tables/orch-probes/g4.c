#include <cerastes.h>
enum E { A = 1, B = 2 };
struct S { unsigned bf : 3; };
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
    return _Generic(((struct S *)0)->bf, unsigned int: B, default: A);
}
