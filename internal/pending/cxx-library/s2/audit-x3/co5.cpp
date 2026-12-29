#include <cerastes.h>
#include <arpa/inet.h>
struct htons_t { int v; };
template <class T> struct Box { T htons; };
struct S { int htons; explicit S(int x) CERASTES_REQUIRES(x < 100) CERASTES_ENSURES(htons == x) : htons(x) {} };
int main()
    CERASTES_ENSURES(r, r == 3)
{
    S s(3);
    return s.htons;
}
