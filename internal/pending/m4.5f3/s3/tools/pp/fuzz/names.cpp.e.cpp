#include <cstddef>
#include <sys/cdefs.h>
#define CAT(a,b) a##b
#define XCAT(a,b) CAT(a,b)
#define CAT3(a,b,c) a##b##c
#define XCAT3(a,b,c) CAT3(a,b,c)
#define XUR EAT(
#define Q EAT(
#define EAT(...)
#define Z 1
#define F(args...) X ## args
#define G(args...) X ## args
int v1 = (0 F(UR"d1(") _Pragma("push_macro(\"Z\")") ) Q ")d1"));
#undef Z
#define Z 2
int v2 = (0 G(UR"d1(") _Pragma("pop_macro(\"Z\")") ) Q ")d1"));
int final_counter = Z;
