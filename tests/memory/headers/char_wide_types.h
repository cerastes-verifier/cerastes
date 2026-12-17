// Helper header of char_reject_utf16_init.c and char_reject_utf32_init.c: the types of the u"" and U"" elements.
// C++ has char16_t and char32_t as keywords. C23 declares them only in <uchar.h>, which macOS's SDK lacks for C, so
// C uses the types they are defined as (C23 7.28: uint_least16_t and uint_least32_t); an array of that type is
// initialized by a u"..." or U"..." literal in C, the declaration the two tests pin as refused.
#ifdef __cplusplus
typedef char16_t wide16_t;
typedef char32_t wide32_t;
#else
#include <stdint.h>
typedef uint_least16_t wide16_t;
typedef uint_least32_t wide32_t;
#endif
