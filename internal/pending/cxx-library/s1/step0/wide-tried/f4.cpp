#include <string>
#include <cerastes.h>
enum E : int { e = std::char_traits<wchar_t>::compare(L"a", L"\xffffffff", 1) };
int main()
{
    CERASTES_CHECK(e == 1);
    return 0;
}
