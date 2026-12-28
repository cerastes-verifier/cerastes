#include <cerastes.h>

int main()
    CERASTES_ENSURES(r, r == 4)
{
    return sizeof(decltype(__STDCPP_DEFAULT_NEW_ALIGNMENT__)) == 4 ? 4 : 8;
}
