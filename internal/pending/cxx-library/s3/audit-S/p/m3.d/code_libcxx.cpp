#define _LIBCPP_ABI_NO_ITERATOR_BASES 1
#define _LIBCPP_HARDENING_MODE _LIBCPP_HARDENING_MODE_DEBUG
#define _LIBCPP_ABI_BOUNDED_ITERATORS 1
#define _LIBCPP_ABI_ALTERNATE_STRING_LAYOUT 1
#define _GLIBCXX_ASSERTIONS 1
#define _GLIBCXX_CONCEPT_CHECKS 1
#include <cerastes.h>
#include <string>
#include <vector>
#include <map>
#include <list>
#include <memory>
#include <span>
#include <optional>
#include <sstream>
#include <locale>
#include <ios>
long long f0() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::string); }
long long f1() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::string); }
long long f2() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::vector<int>); }
long long f3() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::vector<int>); }
long long f4() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::vector<int>::iterator); }
long long f5() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::vector<int>::iterator); }
long long f6() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::map<int, int>); }
long long f7() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::map<int, int>); }
long long f8() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::list<int>); }
long long f9() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::list<int>); }
long long f10() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::shared_ptr<int>); }
long long f11() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::shared_ptr<int>); }
long long f12() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::optional<std::string>); }
long long f13() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::optional<std::string>); }
long long f14() CERASTES_ENSURES(r, r == 280) { return (long long)sizeof(std::stringstream); }
long long f15() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::stringstream); }
long long f16() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::locale); }
long long f17() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::locale); }
long long f18() CERASTES_ENSURES(r, r == 136) { return (long long)sizeof(std::ios_base); }
long long f19() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::ios_base); }
long long f20() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::vector<bool>); }
long long f21() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::vector<bool>); }
long long f22() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::string::iterator); }
long long f23() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::string::iterator); }
long long f24() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::unique_ptr<int[]>); }
long long f25() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(std::unique_ptr<int[]>); }
