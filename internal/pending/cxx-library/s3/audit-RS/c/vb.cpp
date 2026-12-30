#include <algorithm>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <tuple>
#include <optional>
#include <memory>
#include <thread>
#include <future>
#include <regex>
#include <filesystem>
#include <any>
#include <variant>
#include <list>
#include <map>
#include <unordered_map>
#include <chrono>
#include <condition_variable>
#include <semaphore>
#include <latch>
#include <coroutine>
#include <random>
#include <complex>
#include <locale>
#include <iterator>
#include <system_error>
#include <stdexcept>
#include <typeindex>
#include <memory_resource>
#include <scoped_allocator>
#define N [[no_unique_address]]
template<class T> struct M1 { N T d; char c; };
template<class T> struct M2 { N T d; int c; };
template<class T> struct M3 { N M1<T> d; char c; };
template<class T> struct M4 { N T a; N T b; char c; };
template<class T> struct M5 { char x; N M4<T> a; short c; };
template<class T> struct B1 : T { char c; };
template<class T> struct B2 : B1<T> { N T d; char k; };
#define R(...) printf("%-45s %zu %zu %zu %zu %zu %zu %zu | %zu\n", #__VA_ARGS__, sizeof(M1<__VA_ARGS__>), sizeof(M2<__VA_ARGS__>), sizeof(M3<__VA_ARGS__>), sizeof(M4<__VA_ARGS__>), sizeof(M5<__VA_ARGS__>), sizeof(B1<__VA_ARGS__>), sizeof(B2<__VA_ARGS__>), sizeof(std::ranges::in_found_result<__VA_ARGS__>));
int main() { R(std::ostringstream) R(std::istringstream) R(std::stringstream) R(std::ofstream) R(std::ifstream) R(std::fstream) R(std::ostream) R(std::istream) R(std::iostream) R(std::ios) R(std::stringbuf) R(std::filebuf)
 R(std::string) R(std::any) R(std::optional<char>) R(std::optional<std::string>) R(std::variant<char,int>) R(std::thread) R(std::mutex) R(std::condition_variable) R(std::future<int>) R(std::regex) R(std::smatch) R(std::filesystem::path)
 R(std::filesystem::directory_entry) R(std::filesystem::directory_iterator) R(std::filesystem::file_status) R(std::filesystem::space_info) R(std::filesystem::recursive_directory_iterator) R(std::unordered_map<int,int>) R(std::map<int,int>) R(std::list<int>) R(std::shared_ptr<int>) R(std::random_device) R(std::locale) R(std::error_code) R(std::error_condition) R(std::runtime_error) R(std::system_error)
 R(std::type_index) R(std::pmr::monotonic_buffer_resource) R(std::pmr::pool_options) R(std::binary_semaphore) R(std::latch) R(std::chrono::year_month_day) R(std::chrono::month_day_last) R(std::chrono::year_month_weekday) R(std::chrono::zoned_time<std::chrono::seconds>) R(std::chrono::sys_info) R(std::chrono::local_info) R(std::chrono::leap_second) R(std::uniform_int_distribution<char>) R(std::uniform_int_distribution<int>::param_type) R(std::normal_distribution<double>) R(std::normal_distribution<double>::param_type) R(std::bernoulli_distribution) R(std::poisson_distribution<int>) R(std::student_t_distribution<double>) R(std::binomial_distribution<int>) R(std::seed_seq) R(std::complex<long double>) R(std::sub_match<const char*>) R(std::regex_iterator<const char*>) R(std::regex_token_iterator<const char*>) R(std::istream_iterator<int>) R(std::istreambuf_iterator<char>) R(std::basic_regex<wchar_t>) R(std::fpos<std::mbstate_t>) R(std::div_t) R(std::lldiv_t) R(std::mbstate_t) }
