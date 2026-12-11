#include <sys/cdefs.h>
#define CAT(a,b) a##b
#define XCAT(a,b) CAT(a,b)
#define CAT3(a,b,c) a##b##c
#define XCAT3(a,b,c) CAT3(a,b,c)
#define CAT3(a,b,c) a ## b ## c
#define Q EAT(
#define EAT(...)
#define Z 1
int vv = (CAT3(0x2f, , '1 _Pragma("push_macro(\"Z\")") Q \'x') ));
#undef Z
#define Z 2
int vw = (CAT3(0x2f, , '1 _Pragma("pop_macro(\"Z\")") Q \'x') ));
int final_counter = Z;
