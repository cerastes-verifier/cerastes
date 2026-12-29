#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);

int in_a_body_alias()
    CERASTES_ENSURES(r, r == 4)
{
    using A = std::remove_const<decltype(hh(int{}, 1))>::type;
    return (int)sizeof(A);
}
