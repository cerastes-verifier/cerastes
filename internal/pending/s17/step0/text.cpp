#include "proto.h"
#include <cstdio>
#define A_(...) pre(__VA_ARGS__)
#define B_(...) pre((__VA_ARGS__) || false)
#define C_(...) pre(CLAUSE_(__VA_ARGS__))
#define D_(...) pre(cerastes::detail_::nested_() || cerastes::detail_::clause_{}(#__VA_ARGS__ ? static_cast<bool>(__VA_ARGS__) : false))
int a(int n) A_(n > 0) { return n; }
int b(int n) B_(n > 0) { return n; }
int c(int n)
    C_(n > 0)
    C_(n > 1 &&
       n > 2)
{ return n; }
int main(int argc, char**) { 
#if K == 1
    return a(argc - 1);
#elif K == 2
    return b(argc - 1);
#elif K == 3
    return c(argc - 1);
#elif K == 4
    return c(argc);
#elif K == 5
    return c(argc + 1);
#endif
}
