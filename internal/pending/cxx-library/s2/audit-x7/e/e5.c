#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#define E()
#define E2()
#define E3()
#define E4()
#define EVAL(x) x
#define EVAL2(x) x
#define ID(x) x
#define P(a, b, c) c##0
#define A2 1, 2
#define W(x) x, 2
#define VA(...) __VA_ARGS__
#define UNP VA E()
#define MID UNP (1, 2)
#define L(q) EVAL(EVAL2(q(MID, SHRT_MAX)))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return L(P E E2 E3()()()) == 327670;
}
