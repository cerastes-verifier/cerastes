#define H(x) __has_##x
#if H(include)("cxx.cpp")
int a = 1;
#endif
int q = H(include)("cxx.cpp");
#define CAT(a, b) a##b
#if CAT(__has_, embed)("data.bin")
int e = 1;
#endif
