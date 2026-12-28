#include <string>
#include <cerastes.h>
template <int N> int f()
{
    if constexpr (N > 0)
    {
        return 1;
    }
    else
    {
        return 2;
    }
}
int main()
{
    int r = f<std::char_traits<wchar_t>::compare(L"a", L"\xffffffff", 1)>();
    CERASTES_CHECK(r == 1);
    return 0;
}
