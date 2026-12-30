#include <cstdio>
struct DefCtor { DefCtor() = default; int i; char c; };
struct DelCopy { DelCopy(const DelCopy&) = delete; int i; char c; };
struct __attribute__((packed)) PackD { char c; DefCtor n; };
#pragma pack(push, 1)
struct Pragma1 { char c; alignas(4) int i; char d; };
#pragma pack(pop)
struct BaseOfDef : DefCtor { char d; };
struct BaseOfDel : DelCopy { char d; };
struct NuaDef { [[no_unique_address]] DefCtor n; char d; };
int main() { std::printf("Pragma1 %zu/%zu BaseOfDel %zu BaseOfDef %zu PackD %zu/%zu NuaDef %zu\n", sizeof(Pragma1), alignof(Pragma1), sizeof(BaseOfDel), sizeof(BaseOfDef), sizeof(PackD), alignof(PackD), sizeof(NuaDef)); }
