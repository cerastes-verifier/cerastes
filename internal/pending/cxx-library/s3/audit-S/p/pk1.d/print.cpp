#pragma pack(push, 1)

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
#include <cstdio>
int main(){
  std::printf("%lld\n", (long long)sizeof(std::pair<char, long>));
  std::printf("%lld\n", (long long)alignof(std::pair<char, long>));
  std::printf("%lld\n", (long long)sizeof(std::atomic<long>));
  std::printf("%lld\n", (long long)alignof(std::atomic<long>));
  std::printf("%lld\n", (long long)sizeof(std::atomic<char>));
  std::printf("%lld\n", (long long)alignof(std::atomic<char>));
  std::printf("%lld\n", (long long)sizeof(std::pair<char, std::atomic<int>>));
  std::printf("%lld\n", (long long)alignof(std::pair<char, std::atomic<int>>));
  std::printf("%lld\n", (long long)sizeof(std::tuple<char, long, char>));
  std::printf("%lld\n", (long long)alignof(std::tuple<char, long, char>));
  std::printf("%lld\n", (long long)sizeof(std::optional<long>));
  std::printf("%lld\n", (long long)alignof(std::optional<long>));
  std::printf("%lld\n", (long long)sizeof(std::string));
  std::printf("%lld\n", (long long)alignof(std::string));
  std::printf("%lld\n", (long long)sizeof(std::map<char, long>::value_type));
  std::printf("%lld\n", (long long)alignof(std::map<char, long>::value_type));
  std::printf("%lld\n", (long long)sizeof(std::shared_ptr<int>));
  std::printf("%lld\n", (long long)alignof(std::shared_ptr<int>));
  std::printf("%lld\n", (long long)sizeof(std::function<void()>));
  std::printf("%lld\n", (long long)alignof(std::function<void()>));
  std::printf("%lld\n", (long long)sizeof(std::any));
  std::printf("%lld\n", (long long)alignof(std::any));
  std::printf("%lld\n", (long long)sizeof(std::variant<char, long>));
  std::printf("%lld\n", (long long)alignof(std::variant<char, long>));
  std::printf("%lld\n", (long long)sizeof(std::max_align_t));
  std::printf("%lld\n", (long long)alignof(std::max_align_t));
  std::printf("%lld\n", (long long)sizeof(std::mutex));
  std::printf("%lld\n", (long long)alignof(std::mutex));
  std::printf("%lld\n", (long long)sizeof(std::vector<bool>));
  std::printf("%lld\n", (long long)alignof(std::vector<bool>));
  std::printf("%lld\n", (long long)sizeof(std::unique_ptr<int>));
  std::printf("%lld\n", (long long)alignof(std::unique_ptr<int>));
  std::printf("%lld\n", (long long)sizeof(std::error_code));
  std::printf("%lld\n", (long long)alignof(std::error_code));
  std::printf("%lld\n", (long long)sizeof(std::set<long>::node_type));
  std::printf("%lld\n", (long long)alignof(std::set<long>::node_type));
  std::printf("%lld\n", (long long)sizeof(std::ranges::in_found_result<long>));
  std::printf("%lld\n", (long long)alignof(std::ranges::in_found_result<long>));
  std::printf("%lld\n", (long long)sizeof(std::string_view));
  std::printf("%lld\n", (long long)alignof(std::string_view));
  std::printf("%lld\n", (long long)sizeof(std::complex<long double>));
  std::printf("%lld\n", (long long)alignof(std::complex<long double>));
  std::printf("%lld\n", (long long)sizeof(std::exception_ptr));
  std::printf("%lld\n", (long long)alignof(std::exception_ptr));
  std::printf("%lld\n", (long long)sizeof(std::thread));
  std::printf("%lld\n", (long long)alignof(std::thread));
  std::printf("%lld\n", (long long)sizeof(std::atomic_flag));
  std::printf("%lld\n", (long long)alignof(std::atomic_flag));
  std::printf("%lld\n", (long long)sizeof(std::atomic<long long>));
  std::printf("%lld\n", (long long)alignof(std::atomic<long long>));
  std::printf("%lld\n", (long long)sizeof(std::pair<char, std::atomic<long>>));
  std::printf("%lld\n", (long long)alignof(std::pair<char, std::atomic<long>>));
}
