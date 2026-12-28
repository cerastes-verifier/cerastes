#include <string>
#include <cstdio>
int* f() { return (int*)(sizeof(std::string) - 24); }
int f6(int n) { int* p = (int*)(sizeof(std::string) - 24); return p == nullptr ? n : 2; }
int g; int h;
int* f2() { return (&g + 1 == &h) ? &g : nullptr; }
int f2r() { return (&g + 1 == &h) || (&h + 1 == &g); }
int main() { std::printf("a1 %p a6 %d a2 %p adjacent %d\n", (void*)f(), f6(1), (void*)f2(), f2r()); }
