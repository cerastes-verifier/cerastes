#include <string_view>
#include <cerastes.h>
constexpr bool less = std::wstring_view(L"a") < std::wstring_view(L"\xffffffff");
int main()
{
    CERASTES_CHECK(less);
    return 0;
}
