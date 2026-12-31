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
#pragma pack(push, 1)
static_assert((long long)sizeof(std::pair<char, long>) == 16, "");
static_assert((long long)alignof(std::pair<char, long>) == 8, "");
static_assert((long long)sizeof(std::atomic<long>) == 8, "");
static_assert((long long)alignof(std::atomic<long>) == 8, "");
static_assert((long long)sizeof(std::atomic<char>) == 1, "");
static_assert((long long)alignof(std::atomic<char>) == 1, "");
static_assert((long long)sizeof(std::pair<char, std::atomic<int>>) == 8, "");
static_assert((long long)alignof(std::pair<char, std::atomic<int>>) == 4, "");
static_assert((long long)sizeof(std::tuple<char, long, char>) == 24, "");
static_assert((long long)alignof(std::tuple<char, long, char>) == 8, "");
static_assert((long long)sizeof(std::optional<long>) == 16, "");
static_assert((long long)alignof(std::optional<long>) == 8, "");
static_assert((long long)sizeof(std::string) == 24, "");
static_assert((long long)alignof(std::string) == 8, "");
static_assert((long long)sizeof(std::map<char, long>::value_type) == 16, "");
static_assert((long long)alignof(std::map<char, long>::value_type) == 8, "");
static_assert((long long)sizeof(std::shared_ptr<int>) == 16, "");
static_assert((long long)alignof(std::shared_ptr<int>) == 8, "");
static_assert((long long)sizeof(std::function<void()>) == 48, "");
static_assert((long long)alignof(std::function<void()>) == 16, "");
static_assert((long long)sizeof(std::any) == 32, "");
static_assert((long long)alignof(std::any) == 8, "");
static_assert((long long)sizeof(std::variant<char, long>) == 16, "");
static_assert((long long)alignof(std::variant<char, long>) == 8, "");
static_assert((long long)sizeof(std::max_align_t) == 32, "");
static_assert((long long)alignof(std::max_align_t) == 16, "");
static_assert((long long)sizeof(std::mutex) == 40, "");
static_assert((long long)alignof(std::mutex) == 8, "");
static_assert((long long)sizeof(std::vector<bool>) == 24, "");
static_assert((long long)alignof(std::vector<bool>) == 8, "");
static_assert((long long)sizeof(std::unique_ptr<int>) == 8, "");
static_assert((long long)alignof(std::unique_ptr<int>) == 8, "");
static_assert((long long)sizeof(std::error_code) == 16, "");
static_assert((long long)alignof(std::error_code) == 8, "");
static_assert((long long)sizeof(std::set<long>::node_type) == 16, "");
static_assert((long long)alignof(std::set<long>::node_type) == 8, "");
static_assert((long long)sizeof(std::ranges::in_found_result<long>) == 16, "");
static_assert((long long)alignof(std::ranges::in_found_result<long>) == 8, "");
static_assert((long long)sizeof(std::string_view) == 16, "");
static_assert((long long)alignof(std::string_view) == 8, "");
static_assert((long long)sizeof(std::complex<long double>) == 32, "");
static_assert((long long)alignof(std::complex<long double>) == 16, "");
static_assert((long long)sizeof(std::exception_ptr) == 8, "");
static_assert((long long)alignof(std::exception_ptr) == 8, "");
static_assert((long long)sizeof(std::thread) == 8, "");
static_assert((long long)alignof(std::thread) == 8, "");
static_assert((long long)sizeof(std::atomic_flag) == 1, "");
static_assert((long long)alignof(std::atomic_flag) == 1, "");
static_assert((long long)sizeof(std::atomic<long long>) == 8, "");
static_assert((long long)alignof(std::atomic<long long>) == 8, "");
static_assert((long long)sizeof(std::pair<char, std::atomic<long>>) == 16, "");
static_assert((long long)alignof(std::pair<char, std::atomic<long>>) == 8, "");
