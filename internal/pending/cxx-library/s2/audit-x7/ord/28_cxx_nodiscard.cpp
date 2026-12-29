#include <cerastes.h>
#include <cstdint>
#include <cstddef>
#if defined(__cpp_consteval)
#define MY_CONSTEVAL consteval
#else
#define MY_CONSTEVAL constexpr
#endif
#ifdef __cpp_lib_span
#define HAVE_SPAN 1
#endif
#define DECLARE_ID(T) struct T##_id { std::uint32_t value; }; constexpr T##_id T##_none { UINT32_C(0) }
DECLARE_ID(user);
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return user_none.value == 0 ? 1 : 0;
}
