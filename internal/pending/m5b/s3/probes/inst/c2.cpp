#include <cerastes.h>
template <class T> constexpr bool isc = requires { sizeof(T); };
struct Y;
#ifdef __EDG__
[[cerastes::ghost(bool gb = isc<Y>)]];
#endif
int k(int);
struct Y { int a; };
static_assert(isc<Y>);
