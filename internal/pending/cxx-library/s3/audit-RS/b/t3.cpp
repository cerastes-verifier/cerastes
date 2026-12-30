#include <cerastes.h>
#include <utility>
#include <string>
#include <optional>
#include <tuple>
#include <atomic>
#include <algorithm>
#include <ranges>
#include <vector>
#include <list>
#include <type_traits>
using PI = std::pair<int, char>;
typedef std::pair<int, char> PT;
extern PI* gp;
PI mk(int);
std::string ms();
using D1 = decltype(mk(1));
using D2 = __typeof__(mk(1));
using D3 = std::remove_reference_t<decltype(*gp)>;
using D4 = const decltype(mk(1));
using D5 = decltype(mk(1))&;
using D6 = D1;
template<class T> using AT = decltype(T());
template<class T> using AU = std::pair<T, char>;
template<class T> using AV = std::remove_cvref_t<T>;
typedef decltype(std::make_pair(1, 'c')) D7;
using D8 = decltype(nullptr, PI());
using D9 = __typeof__(PI);
using R1 = std::ranges::in_found_result<int>;
using R2 = std::ranges::in_found_result<R1>;
unsigned long a01() { return sizeof(D1); }
unsigned long a02() { return sizeof(D2); }
unsigned long a03() { return sizeof(D3); }
unsigned long a04() { return sizeof(D4); }
unsigned long a05() { return sizeof(D5); }
unsigned long a06() { return sizeof(D6); }
unsigned long a07() { return sizeof(AT<PI>); }
unsigned long a08() { return sizeof(AU<int>); }
unsigned long a09() { return sizeof(AV<const PI&>); }
unsigned long a10() { return sizeof(D7); }
unsigned long a11() { return sizeof(D8); }
unsigned long a12() { return sizeof(D9); }
unsigned long a13() { return alignof(D5); }
unsigned long a14() { return alignof(std::string); }
unsigned long a15() { return sizeof(std::ranges::iterator_t<std::string>); }
unsigned long a16() { return sizeof(std::ranges::iterator_t<decltype(ms())>); }
unsigned long a17() { return sizeof(std::decay_t<decltype(ms())>); }
unsigned long a18() { return sizeof(std::add_lvalue_reference_t<PI>); }
unsigned long a19() { return sizeof(std::pair<int,char>&&); }
unsigned long a20() { return sizeof(typename std::remove_reference<decltype(*gp)>::type); }
unsigned long a21() { return sizeof(std::invoke_result_t<decltype(mk), int>); }
unsigned long a22() { return sizeof(std::pair<decltype(mk(1)), char>); }
unsigned long a23() { return sizeof(std::type_identity_t<__typeof__(mk(1))>); }
unsigned long a24() { return sizeof(__typeof__(std::pair<int, char>)); }
unsigned long a25() { return sizeof(R2); }
unsigned long a26() { return sizeof(R2&); }
unsigned long a27() { return alignof(R2); }
unsigned long a28() { return sizeof(std::atomic<R2>); }
bool a29() { return std::atomic<R2>::is_always_lock_free; }
unsigned long a30() { return std::atomic_ref<R2>::required_alignment; }
bool a31() { return std::is_trivially_copyable_v<R2>; }
bool a32() { return std::has_unique_object_representations_v<R2>; }
unsigned long a33() { return sizeof(std::pair<int, R2>); }
unsigned long a34() { return sizeof(std::vector<R2>); }
unsigned long a35() { return sizeof(std::vector<R2>::iterator); }
unsigned long a36() { return sizeof(std::_List_node<R2>); }
unsigned long a37() { return sizeof(std::tuple<R1, char>); }
unsigned long a38() { return sizeof(std::optional<R2>); }
unsigned long a39() { return sizeof(std::tuple<R2>); }
unsigned long a40() { char a[sizeof(R2)]; a[0] = 1; return sizeof a; }
constexpr unsigned long kk = sizeof(R2);
unsigned long a41() { return kk; }
unsigned long a42() { return std::integral_constant<unsigned long, sizeof(R2)>::value; }
bool a43() { return std::atomic_ref<R2>::is_always_lock_free; }
unsigned long a44() { if constexpr (sizeof(R2) == 12) return 1; else return 2; }
bool a45() { return sizeof(R2) == 12 ? true : false; }
unsigned long a46() { return sizeof(std::conditional_t<(sizeof(R2) > 8), PI, char>); }
unsigned long a47(int k) { switch (k) { case sizeof(R2): return 1; } return 0; }
enum { EE = sizeof(R2) };
unsigned long a48() { return EE; }
unsigned long a49() { return __alignof__(R2); }
unsigned long a50() { return __datasizeof(R1); }
unsigned long a51() { static_assert(sizeof(R2) == 12); return 1; }
unsigned long a52() { return sizeof(std::pair<char[sizeof(R2)], char>); }
bool a53() { return std::is_same_v<std::conditional_t<sizeof(R2) == 12, int, char>, int>; }
bool a54() { return std::atomic<R2>::is_always_lock_free; }
bool a55() { return __atomic_always_lock_free(sizeof(R2), 0); }
bool a56() { return noexcept(std::declval<R2>()); }
