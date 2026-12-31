#include <cerastes.h>
#include <utility>
#include <tuple>
#include <optional>
#include <variant>
#include <atomic>
#include <memory>
#include <complex>
struct P { int i; char c; };
struct NonPod { NonPod(); int i; char c; };
struct DefCtor { DefCtor() = default; int i; char c; };
struct DelCopy { DelCopy(const DelCopy&) = delete; int i; char c; };
struct DefDtor { ~DefDtor() = default; int i; char c; };
struct PrivM { int i; private: char c; };
struct WithNsdmi { int i = 0; char c; };
struct __attribute__((packed)) PackNP { char c; NonPod n; };
struct __attribute__((packed)) PackP { char c; P n; };
struct __attribute__((packed)) PackD { char c; DefCtor n; };
struct __attribute__((packed)) PackL { char c; long l; };
#pragma pack(push, 2)
struct Pragma2 { char c; long l; NonPod n; };
#pragma pack(pop)
#pragma pack(push, 1)
struct Pragma1 { char c; alignas(4) int i; char d; };
#pragma pack(pop)
struct BaseOfNP : NonPod { char d; };
struct BaseOfP : P { char d; };
struct BaseOfDef : DefCtor { char d; };
struct BaseOfDel : DelCopy { char d; };
struct BaseOfDtor : DefDtor { char d; };
struct BaseOfPriv : PrivM { char d; };
struct BaseOfNsdmi : WithNsdmi { char d; };
struct NuaNP { [[no_unique_address]] NonPod n; char d; };
struct NuaP { [[no_unique_address]] P n; char d; };
struct NuaDef { [[no_unique_address]] DefCtor n; char d; };
struct NuaPriv { [[no_unique_address]] PrivM n; char d; };
struct NuaNsdmi { [[no_unique_address]] WithNsdmi n; char d; };
struct BF1 { char a : 3; int b : 5; long c : 40; char d; };
struct BF2 { int a : 3; int : 0; char b; };
struct BF3 { char a; int : 0; };
struct BF4 { char a; long long : 0; char b; };
struct BF5 { char a : 4; char b : 6; short c : 12; };
struct BF6 { bool a : 1; unsigned b : 31; bool c : 1; };
struct BF7 { long long a : 33; int b : 31; char c : 1; };
struct __attribute__((packed)) BF8 { char a : 3; int b : 30; short c : 5; };
struct BF9 { int a : 3; __attribute__((packed)) int b : 30; char c; };
struct BF10 { char a; int b : 3 __attribute__((aligned(8))); char c; };
struct BF11 { unsigned char a : 4; unsigned short b : 12; unsigned int c : 20; };
struct BF12 { long a : 1; char b; long c : 1; };
enum E8 : unsigned char { e8a };
struct BF13 { E8 a : 3; int b : 3; E8 c; };
struct BF14 { __int128 a : 100; char b; };
struct V1 { virtual void f(); char c; };
struct V2 : virtual P { char d; };
struct V3 : virtual NonPod { char d; };
struct V4 : V3 { char e; };
struct A16 { alignas(16) char c; };
struct V5 : virtual A16 { char d; };
struct V6 : V5 { char e; };
struct E {};
struct E2 {};
struct V7 : virtual E { char d; };
struct V8 : E, virtual E2 { E e; };
struct EE : E { E e; };
struct EE2 : E, E2 { [[no_unique_address]] E e; [[no_unique_address]] E2 f; int i; };
struct alignas(8) AE {};
struct AE2 : AE { char c; };
struct AE3 { [[no_unique_address]] AE a; char c; };
union U1 { char c[5]; int i; };
union U2 { char c[9]; long double l; };
union U3 { [[no_unique_address]] E e; };
struct FAM { int n; char c[]; };
struct ZA { int n; char c[0]; };
struct ZA2 { char c[0]; };
struct LD { long double l; char c; };
struct I128 { __int128 i; char c; };
struct F128 { __float128 f; char c; };
struct CLD { _Complex long double z; char c; };
struct MP { int P::* p; void (P::*f)(); char c; };
long long f0() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<P>); }
long long f1() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<P>); }
long long f2() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<NonPod>); }
long long f3() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<NonPod>); }
long long f4() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::tuple<PackNP>); }
long long f5() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<PackNP>); }
long long f6() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::tuple<PackP>); }
long long f7() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<PackP>); }
long long f8() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::tuple<PackD>); }
long long f9() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<PackD>); }
long long f10() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::tuple<PackL>); }
long long f11() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<PackL>); }
long long f12() CERASTES_ENSURES(r, r == 18) { return (long long)sizeof(std::tuple<Pragma2>); }
long long f13() CERASTES_ENSURES(r, r == 2) { return (long long)alignof(std::tuple<Pragma2>); }
long long f14() CERASTES_ENSURES(r, r == 6) { return (long long)sizeof(std::tuple<Pragma1>); }
long long f15() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<Pragma1>); }
long long f16() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BaseOfNP>); }
long long f17() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BaseOfNP>); }
long long f18() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::tuple<BaseOfP>); }
long long f19() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BaseOfP>); }
long long f20() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::tuple<BaseOfDef>); }
long long f21() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BaseOfDef>); }
long long f22() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::tuple<BaseOfDel>); }
long long f23() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BaseOfDel>); }
long long f24() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::tuple<BaseOfDtor>); }
long long f25() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BaseOfDtor>); }
long long f26() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BaseOfPriv>); }
long long f27() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BaseOfPriv>); }
long long f28() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BaseOfNsdmi>); }
long long f29() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BaseOfNsdmi>); }
long long f30() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<NuaNP>); }
long long f31() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<NuaNP>); }
long long f32() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::tuple<NuaP>); }
long long f33() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<NuaP>); }
long long f34() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::tuple<NuaDef>); }
long long f35() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<NuaDef>); }
long long f36() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<NuaPriv>); }
long long f37() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<NuaPriv>); }
long long f38() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<NuaNsdmi>); }
long long f39() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<NuaNsdmi>); }
long long f40() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BF1>); }
long long f41() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<BF1>); }
long long f42() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BF2>); }
long long f43() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BF2>); }
long long f44() CERASTES_ENSURES(r, r == 4) { return (long long)sizeof(std::tuple<BF3>); }
long long f45() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<BF3>); }
long long f46() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::tuple<BF4>); }
long long f47() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<BF4>); }
long long f48() CERASTES_ENSURES(r, r == 4) { return (long long)sizeof(std::tuple<BF5>); }
long long f49() CERASTES_ENSURES(r, r == 2) { return (long long)alignof(std::tuple<BF5>); }
long long f50() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BF6>); }
long long f51() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BF6>); }
long long f52() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<BF7>); }
long long f53() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<BF7>); }
long long f54() CERASTES_ENSURES(r, r == 5) { return (long long)sizeof(std::tuple<BF8>); }
long long f55() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<BF8>); }
long long f56() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BF9>); }
long long f57() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BF9>); }
long long f58() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<BF10>); }
long long f59() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<BF10>); }
long long f60() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BF11>); }
long long f61() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BF11>); }
long long f62() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<BF12>); }
long long f63() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<BF12>); }
long long f64() CERASTES_ENSURES(r, r == 4) { return (long long)sizeof(std::tuple<BF13>); }
long long f65() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<BF13>); }
long long f66() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<BF14>); }
long long f67() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::tuple<BF14>); }
long long f68() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<V1>); }
long long f69() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<V1>); }
long long f70() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::tuple<V2>); }
long long f71() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<V2>); }
long long f72() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::tuple<V3>); }
long long f73() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<V3>); }
long long f74() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::tuple<V4>); }
long long f75() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<V4>); }
long long f76() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::tuple<V5>); }
long long f77() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::tuple<V5>); }
long long f78() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::tuple<V6>); }
long long f79() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::tuple<V6>); }
long long f80() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<V7>); }
long long f81() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<V7>); }
long long f82() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<V8>); }
long long f83() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<V8>); }
long long f84() CERASTES_ENSURES(r, r == 2) { return (long long)sizeof(std::tuple<EE>); }
long long f85() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<EE>); }
long long f86() CERASTES_ENSURES(r, r == 4) { return (long long)sizeof(std::tuple<EE2>); }
long long f87() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<EE2>); }
long long f88() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<AE>); }
long long f89() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<AE>); }
long long f90() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<AE2>); }
long long f91() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<AE2>); }
long long f92() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<AE3>); }
long long f93() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<AE3>); }
long long f94() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::tuple<U1>); }
long long f95() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<U1>); }
long long f96() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<U2>); }
long long f97() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::tuple<U2>); }
long long f98() CERASTES_ENSURES(r, r == 1) { return (long long)sizeof(std::tuple<U3>); }
long long f99() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<U3>); }
long long f100() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::pair<ZA, char>); }
long long f101() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::pair<ZA, char>); }
long long f102() CERASTES_ENSURES(r, r == 1) { return (long long)sizeof(std::pair<ZA2, char>); }
long long f103() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::pair<ZA2, char>); }
long long f104() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::tuple<LD>); }
long long f105() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::tuple<LD>); }
long long f106() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::tuple<I128>); }
long long f107() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::tuple<I128>); }
long long f108() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::tuple<F128>); }
long long f109() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::tuple<F128>); }
long long f110() CERASTES_ENSURES(r, r == 48) { return (long long)sizeof(std::tuple<CLD>); }
long long f111() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::tuple<CLD>); }
long long f112() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::tuple<MP>); }
long long f113() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<MP>); }
long long f114() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<char, NonPod, char>); }
long long f115() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<char, NonPod, char>); }
long long f116() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<char, P, char>); }
long long f117() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<char, P, char>); }
long long f118() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<char, DefCtor, char>); }
long long f119() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::tuple<char, DefCtor, char>); }
long long f120() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::tuple<E, EE, E2, AE, char>); }
long long f121() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::tuple<E, EE, E2, AE, char>); }
long long f122() CERASTES_ENSURES(r, r == 48) { return (long long)sizeof(std::pair<V6, char>); }
long long f123() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::pair<V6, char>); }
long long f124() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::optional<NonPod>); }
long long f125() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::optional<NonPod>); }
long long f126() CERASTES_ENSURES(r, r == 48) { return (long long)sizeof(std::optional<V6>); }
long long f127() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::optional<V6>); }
long long f128() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::optional<BF7>); }
long long f129() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::optional<BF7>); }
long long f130() CERASTES_ENSURES(r, r == 48) { return (long long)sizeof(std::variant<NonPod, char, V6>); }
long long f131() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::variant<NonPod, char, V6>); }
long long f132() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::optional<long double>); }
long long f133() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::optional<long double>); }
long long f134() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::variant<long double, __int128>); }
long long f135() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::variant<long double, __int128>); }
long long f136() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::complex<long double>); }
long long f137() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::complex<long double>); }
long long f138() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::atomic<P>); }
long long f139() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::atomic<P>); }
long long f140() CERASTES_ENSURES(r, r == 4) { return (long long)sizeof(std::atomic<BF5>); }
long long f141() CERASTES_ENSURES(r, r == 4) { return (long long)alignof(std::atomic<BF5>); }
long long f142() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::atomic<LD>); }
long long f143() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::atomic<LD>); }
long long f144() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::atomic<__int128>); }
long long f145() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::atomic<__int128>); }
long long f146() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::atomic<long double>); }
long long f147() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::atomic<long double>); }
