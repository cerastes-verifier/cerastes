#include <stdarg.h>
static_assert(sizeof(va_list) == 1, "s1");
static_assert(sizeof(va_list) == 4, "s4");
static_assert(sizeof(va_list) == 16, "s16");
static_assert(sizeof(va_list) == 24, "s24");
static_assert(sizeof(va_list) == 32, "s32");
static_assert(_Alignof(va_list) == 8, "a8");
static_assert(sizeof(__builtin_va_list) == 8, "b8");
static_assert(sizeof(__builtin_va_list) == 32, "b32");
