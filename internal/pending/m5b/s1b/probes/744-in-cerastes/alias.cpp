#include <cerastes.h>
typedef int F(int x) [[cerastes::requires(x > 0)]] [[cerastes::ensures(r, r > 0)]];
template <class U> using A = int (*)(int);
template <class U> using A = F*;
int use(A<int> p) [[cerastes::requires(p != nullptr)]] [[cerastes::ensures(true)]]
{
    return p(-5);
}
