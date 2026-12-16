#include <stddef.h>
#include <uchar.h>
char z[] = "a\0b";
char adj[] = "ab" "c";
char hex[] = "\xff\x80";
char u8a[] = u8"ab\xc3\xa9";
wchar_t w[] = L"ab";
char16_t u16[] = u"ab";
char32_t u32[] = U"ab";
char tz[3] = "ab";
