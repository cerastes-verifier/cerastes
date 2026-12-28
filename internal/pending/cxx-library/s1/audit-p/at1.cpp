#include <cstdlib>
#include <cstring>
struct one { char c; };
struct two { char c[2]; };
one p1(void* (*)(unsigned long)); two p1(...);
one p2(void (*)(void*)); two p2(...);
one p3(void* (*)(void*, const void*, unsigned long)); two p3(...);
one p4(char* (*)(char*, const char*)); two p4(...);
one p5(void* (*)(void*, int, unsigned long)); two p5(...);
one p6(char* (*)(char*, const char*, unsigned long)); two p6(...);
one p7(void* (*)(unsigned long, unsigned long)); two p7(...);
#define B(e, n) ((unsigned long)(sizeof(e) == 1) << n)
char (*fp)[1 + (B(p1(&std::malloc), 0) | B(p2(&std::free), 1) | B(p3(&std::memcpy), 2) | B(p4(&std::strcpy), 3) | B(p5(&std::memset), 4) | B(p6(&std::strncpy), 5) | B(p7(&std::calloc), 6))] = 1;
