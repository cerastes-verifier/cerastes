#define CAT(a, b) a##b
#define G(...) (1 __VA_OPT__(+ 1))
#define GG(x) G(x)
#define ARM GG(CAT(VLIBC_, STDLIB_H))
