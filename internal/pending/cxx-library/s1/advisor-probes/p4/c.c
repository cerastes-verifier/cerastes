#define XS_(x) #x
#define XS(x) XS_(x)
#include <string.h>
_Static_assert(sizeof(XS(VLIBC_STRING_H)) == 15, "C_STRING_IS_EMPTY");
_Static_assert(sizeof(XS(VLIBC_STRING_H)) == 1, "C_STRING_IS_THE_NAME");
