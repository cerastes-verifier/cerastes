#include <string_view>
#include <cerastes.h>
int main()
{
    static_assert(std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"));
    return 0;
}
