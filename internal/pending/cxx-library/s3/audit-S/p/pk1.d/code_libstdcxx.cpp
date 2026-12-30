#pragma pack(push, 1)
#include <cerastes.h>
#include <utility>
#include <atomic>
#include <tuple>
#include <optional>
#include <string>
#include <map>
#include <set>
#include <memory>
#include <functional>
#include <any>
#include <variant>
#include <cstddef>
#include <mutex>
#include <vector>
#include <system_error>
#include <algorithm>
#include <string_view>
#include <complex>
#include <exception>
#include <thread>
#pragma pack(pop)
long long f0() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::pair<char, long>); }
long long f1() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::pair<char, long>); }
long long f2() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::atomic<long>); }
long long f3() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::atomic<long>); }
long long f4() CERASTES_ENSURES(r, r == 1) { return (long long)sizeof(std::atomic<char>); }
long long f5() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::atomic<char>); }
long long f6() CERASTES_ENSURES(r, r == 5) { return (long long)sizeof(std::pair<char, std::atomic<int>>); }
long long f7() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::pair<char, std::atomic<int>>); }
long long f8() CERASTES_ENSURES(r, r == 10) { return (long long)sizeof(std::tuple<char, long, char>); }
long long f9() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::tuple<char, long, char>); }
long long f10() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::optional<long>); }
long long f11() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::optional<long>); }
long long f12() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::string); }
long long f13() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::string); }
long long f14() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::map<char, long>::value_type); }
long long f15() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::map<char, long>::value_type); }
long long f16() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::shared_ptr<int>); }
long long f17() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::shared_ptr<int>); }
long long f18() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::function<void()>); }
long long f19() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::function<void()>); }
long long f20() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::any); }
long long f21() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::any); }
long long f22() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::variant<char, long>); }
long long f23() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::variant<char, long>); }
long long f24() CERASTES_ENSURES(r, r == 24) { return (long long)sizeof(std::max_align_t); }
long long f25() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::max_align_t); }
long long f26() CERASTES_ENSURES(r, r == 40) { return (long long)sizeof(std::mutex); }
long long f27() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::mutex); }
long long f28() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::vector<bool>); }
long long f29() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::vector<bool>); }
long long f30() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::unique_ptr<int>); }
long long f31() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::unique_ptr<int>); }
long long f32() CERASTES_ENSURES(r, r == 12) { return (long long)sizeof(std::error_code); }
long long f33() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::error_code); }
long long f34() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::set<long>::node_type); }
long long f35() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::set<long>::node_type); }
long long f36() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::ranges::in_found_result<long>); }
long long f37() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::ranges::in_found_result<long>); }
long long f38() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(std::string_view); }
long long f39() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::string_view); }
long long f40() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::complex<long double>); }
long long f41() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::complex<long double>); }
long long f42() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::exception_ptr); }
long long f43() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::exception_ptr); }
long long f44() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::thread); }
long long f45() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::thread); }
long long f46() CERASTES_ENSURES(r, r == 1) { return (long long)sizeof(std::atomic_flag); }
long long f47() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::atomic_flag); }
long long f48() CERASTES_ENSURES(r, r == 8) { return (long long)sizeof(std::atomic<long long>); }
long long f49() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::atomic<long long>); }
long long f50() CERASTES_ENSURES(r, r == 9) { return (long long)sizeof(std::pair<char, std::atomic<long>>); }
long long f51() CERASTES_ENSURES(r, r == 1) { return (long long)alignof(std::pair<char, std::atomic<long>>); }
