#include <cerastes.h>
#include <version>
#if __cplusplus >= 202002L
#define HAS20 1
#endif
#ifdef __cpp_concepts
#define HAVE_CONCEPTS 1
#endif
#if defined(__cpp_impl_three_way_comparison) && __cpp_impl_three_way_comparison >= 201907L
#define HAVE_SPACESHIP 1
#endif
#if defined(__cpp_if_constexpr)
#define IF_CONSTEXPR if constexpr
#endif
#ifdef __cpp_char8_t
#define U8 char8_t
#endif
#ifdef __cpp_inline_variables
#define INLINE_VAR inline
#endif
#ifdef __cpp_structured_bindings
#define HAVE_SB 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return HAS20;
}
