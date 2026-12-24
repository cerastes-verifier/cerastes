#include <cerastes.h>
template <class T, class = void> struct isc { static constexpr bool value = false; };
template <class T> struct isc<T, decltype(void(sizeof(T)))> { static constexpr bool value = true; };
struct Y;
CERASTES_REQUIRES(!isc<Y>::value)
int k(int);
struct Y { int a; };
int g() { return isc<Y>::value ? 1 : 2; }
