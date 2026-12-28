#include <string>
#include <cerastes.h>
int main()
{
    int a[std::char_traits<wchar_t>::compare(L"a", L"\xffffffff", 1) + 2] = {};
    a[2] = 1;
    return 0;
}
