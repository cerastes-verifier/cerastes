// the same sizes asked of the program's classes themselves
#include <cerastes.h>
#pragma pack(push, 1)
struct Packed { char c; alignas(4) int i; char d; };
#pragma pack(pop)
struct NoCopy { NoCopy(const NoCopy&) = delete; int i; char c; };
struct Derived : NoCopy { char d; };
struct Plain { Plain() = default; int i; char c; };
struct Derived2 : Plain { char d; };
int a() { return (int)sizeof(Packed); }
int b() { return (int)sizeof(Derived); }
int c() { return (int)sizeof(Derived2); }
int d() { return (int)alignof(Packed); }
int e() { return (int)sizeof(NoCopy); }
int f() { return (int)sizeof(Plain); }
