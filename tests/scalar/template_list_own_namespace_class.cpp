// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0084 C9 (i): a class of the program's own namespace, defined under a qualified name, opens no namespace of the library's: the unqualified names of the file stay the program's own, so `list < n && n > 0` under `<list>` is a comparison and `word` is the namespace's typedef. The twin claims other values.
#include <cerastes.h>
#include <list>
#include <type_traits>

namespace app
{
struct K;
typedef long word;
}

struct app::K
{
    std::remove_const_t<int> v;
    std::remove_const_t<word> w;
};

bool below(int list, int n)
    CERASTES_ENSURES(r, r == (list < n && n > 0))
{
    return list < n && n > 0;
}

int of_the_fields()
    CERASTES_ENSURES(r, r == 7)
{
    app::K k{3, 4};
    return k.v + (int)k.w;
}
