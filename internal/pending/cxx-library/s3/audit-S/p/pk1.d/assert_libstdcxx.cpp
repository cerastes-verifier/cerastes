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
static_assert((long long)sizeof(std::pair<char, long>) == 9, "");
static_assert((long long)alignof(std::pair<char, long>) == 1, "");
static_assert((long long)sizeof(std::atomic<long>) == 8, "");
static_assert((long long)alignof(std::atomic<long>) == 1, "");
static_assert((long long)sizeof(std::atomic<char>) == 1, "");
static_assert((long long)alignof(std::atomic<char>) == 1, "");
static_assert((long long)sizeof(std::pair<char, std::atomic<int>>) == 5, "");
static_assert((long long)alignof(std::pair<char, std::atomic<int>>) == 1, "");
static_assert((long long)sizeof(std::tuple<char, long, char>) == 10, "");
static_assert((long long)alignof(std::tuple<char, long, char>) == 1, "");
static_assert((long long)sizeof(std::optional<long>) == 9, "");
static_assert((long long)alignof(std::optional<long>) == 1, "");
static_assert((long long)sizeof(std::string) == 32, "");
static_assert((long long)alignof(std::string) == 1, "");
static_assert((long long)sizeof(std::map<char, long>::value_type) == 9, "");
static_assert((long long)alignof(std::map<char, long>::value_type) == 1, "");
static_assert((long long)sizeof(std::shared_ptr<int>) == 16, "");
static_assert((long long)alignof(std::shared_ptr<int>) == 1, "");
static_assert((long long)sizeof(std::function<void()>) == 32, "");
static_assert((long long)alignof(std::function<void()>) == 1, "");
static_assert((long long)sizeof(std::any) == 16, "");
static_assert((long long)alignof(std::any) == 1, "");
static_assert((long long)sizeof(std::variant<char, long>) == 9, "");
static_assert((long long)alignof(std::variant<char, long>) == 1, "");
static_assert((long long)sizeof(std::max_align_t) == 24, "");
static_assert((long long)alignof(std::max_align_t) == 1, "");
static_assert((long long)sizeof(std::mutex) == 40, "");
static_assert((long long)alignof(std::mutex) == 1, "");
static_assert((long long)sizeof(std::vector<bool>) == 32, "");
static_assert((long long)alignof(std::vector<bool>) == 1, "");
static_assert((long long)sizeof(std::unique_ptr<int>) == 8, "");
static_assert((long long)alignof(std::unique_ptr<int>) == 1, "");
static_assert((long long)sizeof(std::error_code) == 12, "");
static_assert((long long)alignof(std::error_code) == 1, "");
static_assert((long long)sizeof(std::set<long>::node_type) == 8, "");
static_assert((long long)alignof(std::set<long>::node_type) == 1, "");
static_assert((long long)sizeof(std::ranges::in_found_result<long>) == 9, "");
static_assert((long long)alignof(std::ranges::in_found_result<long>) == 1, "");
static_assert((long long)sizeof(std::string_view) == 16, "");
static_assert((long long)alignof(std::string_view) == 1, "");
static_assert((long long)sizeof(std::complex<long double>) == 32, "");
static_assert((long long)alignof(std::complex<long double>) == 1, "");
static_assert((long long)sizeof(std::exception_ptr) == 8, "");
static_assert((long long)alignof(std::exception_ptr) == 1, "");
static_assert((long long)sizeof(std::thread) == 8, "");
static_assert((long long)alignof(std::thread) == 1, "");
static_assert((long long)sizeof(std::atomic_flag) == 1, "");
static_assert((long long)alignof(std::atomic_flag) == 1, "");
static_assert((long long)sizeof(std::atomic<long long>) == 8, "");
static_assert((long long)alignof(std::atomic<long long>) == 1, "");
static_assert((long long)sizeof(std::pair<char, std::atomic<long>>) == 9, "");
static_assert((long long)alignof(std::pair<char, std::atomic<long>>) == 1, "");
