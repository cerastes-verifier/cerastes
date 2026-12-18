#define PROGHDR "argc.c"
#define P(x) __has_##x
#define CFG P(include)("argc.c")
#include <sysh.h>
int a = SYS_GOT;
