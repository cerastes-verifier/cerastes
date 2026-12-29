#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
enum EA : int { ea };
enum EB : char { eb };
EA he(char*, int);
EB he(long, long);
int pick(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pick(char) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 4) { return 4; }
int pick(unsigned char) CERASTES_ENSURES(r, r == 1) { return 1; }
int f()
    CERASTES_ENSURES(r, r == 4)
{
    std::remove_const<decltype(hh(int{}, 1))>::type v = 0;
    return pick(v);
}
