#include <utility>
#define CAT3(a,b,c) a ## b ## c
#define Q EAT(
#define EAT(...)
#define min 1
int g = CAT3('
, , "x' _LIBCPP_PUSH_MACROS Q \" ") );
#undef min
#define min 2
int h = CAT3('
, , "x' _LIBCPP_POP_MACROS Q \" ") );
int r = min;
