#include <cstdlib>
#include <cstring>
template<class T> struct ne { static const unsigned long long v = 0; };
template<class R, class... P> struct ne<R (*)(P...) noexcept> { static const unsigned long long v = 1; };
#define T(f) ne<decltype(&f)>::v
char (*fp)[1 + (T(::labs) | T(::llabs) << 1 | T(::malloc) << 2 | T(::calloc) << 3 | T(::free) << 4 | T(::abort) << 5 | T(::exit) << 6 | T(::_Exit) << 7 | T(::strlen) << 8 | T(::memcpy) << 9 | T(::memset) << 10 | T(::memcmp) << 11 | T(::strcmp) << 12 | T(::strcpy) << 13 | T(::strncmp) << 14 | T(::strncpy) << 15 | T(::atoi) << 16 | T(::rand) << 17 | T(::realloc) << 18)] = 1;
