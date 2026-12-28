#include <string_view>
#include <cerastes.h>
int main()
{
    int r = 0;
    if constexpr (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"))
    {
        r = 1;
    }
    CERASTES_CHECK(r == 1);
    return 0;
}
