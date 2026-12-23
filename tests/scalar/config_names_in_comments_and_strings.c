// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected config_read_* tests (a rejected twin does not count for the twin rule)
// Pins: the listed names in comments and string literals are no read, and the system headers read all of them freely (<stdlib.h> and <string.h> test `__OPTIMIZE__`, `_FORTIFY_SOURCE`, `__GNUC__`, `__USE_FORTIFY_LEVEL`: the system read is kept)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build: verifies in both modes. The names sit in comments and in the string and character literals of unused macros (a first version initialised local char arrays from them: Silicon timed out on the base, 300 s, so the arrays were dropped: not the rule\'s concern).
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

// The configuration macros named in a comment are no read: __EDG__, __OPTIMIZE__, _FORTIFY_SOURCE, __GNUC__, __has_builtin.
#define NAMES "__EDG__ and __OPTIMIZE__ and _FORTIFY_SOURCE in a string"
#define UNDERSCORE '_'
/* the c2 names too: __FLT_EVAL_METHOD__, __STDC_HOSTED__, __STDC_IEC_559__, __STDC_UTF_16__, __LITTLE_ENDIAN__, __clang_literal_encoding__, __CHAR8_TYPE__, __BITINT_MAXWIDTH__ */
/* and in a block comment: __clang__, __USE_FORTIFY_LEVEL, _LIBCPP_VERSION, linux, unix */

int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  return 3;
}
