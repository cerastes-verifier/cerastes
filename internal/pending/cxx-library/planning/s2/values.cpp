// Spike 2: values of the C++ library that a program can read at compile time, printed one per line.
#include <any>
#include <array>
#include <atomic>
#include <bit>
#include <bitset>
#include <charconv>
#include <chrono>
#include <compare>
#include <complex>
#include <condition_variable>
#include <cctype>
#include <csignal>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <exception>
#include <forward_list>
#include <fstream>
#include <functional>
#include <future>
#include <initializer_list>
#include <ios>
#include <iostream>
#include <list>
#include <locale>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <numeric>
#include <optional>
#include <queue>
#include <regex>
#include <set>
#include <shared_mutex>
#include <span>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <system_error>
#include <thread>
#include <tuple>
#include <type_traits>
#include <typeinfo>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <valarray>
#include <variant>
#include <vector>
#include <version>
#define SZ(...) std::printf("sizeof %s = %zu\nalignof %s = %zu\n", #__VA_ARGS__, sizeof(__VA_ARGS__), #__VA_ARGS__, alignof(__VA_ARGS__))
#define V(...) std::printf("value %s = %lld\n", #__VA_ARGS__, (long long)(__VA_ARGS__))
#define NX(...) std::printf("noexcept %s = %d\n", #__VA_ARGS__, (int)noexcept(__VA_ARGS__))
#define TY(B, ...) std::printf("same %s , %s = %d\n", #__VA_ARGS__, #B, (int)std::is_same_v<__VA_ARGS__, B>)
template <typename... T> using Tup = std::tuple<T...>;
using PairSI = std::pair<std::string, int>;
using MapII = std::map<int, int>;
using UMapII = std::unordered_map<int, int>;
using VarIC = std::variant<int, char>;
using FnV = std::function<void()>;
struct HoldsString { std::string s; int i; };
struct DerivesVector : std::vector<int> { char c; };
int main()
{
    SZ(std::string); SZ(std::wstring); SZ(std::u8string); SZ(std::string_view); SZ(std::vector<int>); SZ(std::vector<bool>);
    SZ(std::deque<int>); SZ(std::list<int>); SZ(std::forward_list<int>); SZ(MapII); SZ(std::set<int>); SZ(UMapII);
    SZ(std::unordered_set<int>); SZ(std::array<int, 3>); SZ(std::span<int>); SZ(std::optional<int>); SZ(std::optional<std::string>);
    SZ(VarIC); SZ(std::any); SZ(FnV); SZ(std::shared_ptr<int>); SZ(std::weak_ptr<int>); SZ(std::unique_ptr<int>);
    SZ(PairSI); SZ(Tup<int, char>); SZ(Tup<char, int, char>); SZ(Tup<std::string, char>); SZ(std::bitset<1>); SZ(std::bitset<65>);
    SZ(std::complex<double>); SZ(std::mutex); SZ(std::recursive_mutex); SZ(std::shared_mutex); SZ(std::condition_variable);
    SZ(std::thread); SZ(std::error_code); SZ(std::error_condition); SZ(std::exception); SZ(std::exception_ptr); SZ(std::runtime_error);
    SZ(std::system_error); SZ(std::type_info); SZ(std::locale); SZ(std::ios_base); SZ(std::ostream); SZ(std::istream); SZ(std::stringstream);
    SZ(std::ifstream); SZ(std::regex); SZ(std::smatch); SZ(std::valarray<int>); SZ(std::queue<int>); SZ(std::stack<int>);
    SZ(std::priority_queue<int>); SZ(std::atomic<int>); SZ(std::atomic<long long>); SZ(std::atomic_flag); SZ(std::once_flag);
    SZ(std::future<int>); SZ(std::promise<int>); SZ(std::chrono::system_clock::time_point); SZ(std::chrono::nanoseconds);
    SZ(std::initializer_list<int>); SZ(std::strong_ordering); SZ(std::partial_ordering); SZ(std::max_align_t); SZ(std::nullptr_t);
    SZ(std::byte); SZ(std::size_t); SZ(std::ptrdiff_t); SZ(std::streamoff); SZ(std::streamsize); SZ(std::streampos); SZ(std::mbstate_t);
    SZ(std::vector<int>::iterator); SZ(std::string::iterator); SZ(std::array<int, 3>::iterator); SZ(std::map<int, int>::iterator);
    SZ(std::deque<int>::iterator); SZ(std::hash<int>); SZ(std::less<int>); SZ(std::allocator<int>); SZ(std::char_traits<char>);
    SZ(std::reference_wrapper<int>); SZ(std::in_place_t); SZ(std::nullopt_t); SZ(std::monostate); SZ(std::to_chars_result);
    SZ(std::from_chars_result); SZ(HoldsString); SZ(DerivesVector); SZ(std::string[2]);

    V(std::string_view("c").compare("a")); V(std::string_view("a").compare("c")); V(std::string_view("abc").find('c'));
    V(std::string_view("abc").compare("ab")); V(std::char_traits<char>::compare("c", "a", 1)); V(std::char_traits<char>::length("abc"));
    V(std::string_view::npos == (std::size_t)-1); V(std::string().capacity()); V(std::string("abc").capacity()); V(std::string().max_size() % 1000);
    V(std::vector<int>().max_size() % 1000); V(std::string_view().max_size() % 1000); V(std::array<int, 3>().max_size());
    V(std::numeric_limits<int>::max()); V(std::numeric_limits<char>::is_signed); V(std::numeric_limits<long double>::digits);
    V(std::numeric_limits<wchar_t>::max()); V(std::numeric_limits<std::streamoff>::digits); V(std::numeric_limits<int>::traps);
    V(std::numeric_limits<bool>::is_modulo); V(std::numeric_limits<int>::is_modulo); V(std::numeric_limits<float>::round_style);
    V(std::numeric_limits<float>::has_denorm); V(std::numeric_limits<double>::tinyness_before);
    V(std::hardware_destructive_interference_size); V(std::hardware_constructive_interference_size);
    V(std::dynamic_extent == (std::size_t)-1); V(std::tuple_size_v<Tup<int, char>>); V(std::variant_size_v<VarIC>); V(std::variant_npos == (std::size_t)-1);
    V(std::gcd(12, 18)); V(std::midpoint(1, 4)); V(std::popcount(7U)); V(std::bit_width(8U)); V(std::min(3, 2)); V(std::max(3, 2));
    V(std::chrono::system_clock::period::den); V(std::chrono::steady_clock::period::den); V(std::chrono::high_resolution_clock::is_steady);
    V(std::chrono::system_clock::is_steady); V(std::ratio<1, 3>::den);
    V((int)std::ios_base::app); V((int)std::ios_base::ate); V((int)std::ios_base::binary); V((int)std::ios_base::in); V((int)std::ios_base::out);
    V((int)std::ios_base::trunc); V((int)std::ios_base::boolalpha); V((int)std::ios_base::dec); V((int)std::ios_base::hex); V((int)std::ios_base::fixed);
    V((int)std::ios_base::left); V((int)std::ios_base::skipws); V((int)std::ios_base::badbit); V((int)std::ios_base::eofbit); V((int)std::ios_base::failbit);
    V((int)std::ios_base::beg); V((int)std::ios_base::cur); V((int)std::ios_base::end); V((int)std::locale::all); V((int)std::locale::collate);
    V((int)std::locale::ctype); V((int)std::locale::numeric); V((int)std::regex_constants::icase); V((int)std::regex_constants::ECMAScript);
    V((int)std::regex_constants::basic); V((int)std::regex_constants::extended); V((int)std::regex_constants::match_not_bol);
    V((int)std::regex_constants::format_sed); V((int)std::regex_constants::error_collate); V((int)std::regex_constants::error_stack);
    V((int)std::launch::async); V((int)std::launch::deferred); V((int)std::future_errc::broken_promise); V((int)std::future_errc::no_state);
    V((int)std::future_status::ready); V((int)std::future_status::timeout); V((int)std::cv_status::timeout); V((int)std::chars_format::scientific);
    V((int)std::chars_format::hex); V((int)std::chars_format::general); V((int)std::memory_order_seq_cst); V((int)std::memory_order::acquire);
    V((int)std::errc::invalid_argument); V((int)std::errc::result_out_of_range); V((int)std::io_errc::stream); V((int)std::float_round_style::round_to_nearest);
    V((int)std::align_val_t(8)); V((int)std::endian::native == (int)std::endian::little); V((int)std::endian::little); V((int)std::endian::big);
    V(std::atomic<int>::is_always_lock_free); V(std::atomic<long long>::is_always_lock_free); V(ATOMIC_INT_LOCK_FREE);
    V(std::is_trivially_copyable_v<std::pair<int, int>>); V(std::is_trivially_copyable_v<Tup<int, int>>); V(std::is_trivially_copyable_v<std::string_view>);
    V(std::is_trivially_copyable_v<std::array<int, 3>>); V(std::is_trivially_copyable_v<std::optional<int>>); V(std::is_trivially_copyable_v<VarIC>);
    V(std::is_trivially_copyable_v<std::span<int>>); V(std::is_trivially_copyable_v<std::reference_wrapper<int>>); V(std::is_trivially_copyable_v<std::error_code>);
    V(std::is_trivially_destructible_v<std::optional<int>>); V(std::is_trivially_default_constructible_v<std::array<int, 3>>);
    V(std::is_trivially_default_constructible_v<std::pair<int, int>>); V(std::is_trivially_copy_assignable_v<std::pair<int, int>>);
    V(std::is_standard_layout_v<std::pair<int, int>>); V(std::is_standard_layout_v<Tup<int, int>>); V(std::is_standard_layout_v<std::string>);
    V(std::is_standard_layout_v<std::vector<int>>); V(std::is_standard_layout_v<std::string_view>); V(std::is_standard_layout_v<std::optional<int>>);
    V(std::is_aggregate_v<std::array<int, 3>>); V(std::is_aggregate_v<std::pair<int, int>>); V(std::is_empty_v<std::allocator<int>>);
    V(std::is_empty_v<std::less<int>>); V(std::is_empty_v<Tup<>>); V(std::is_final_v<std::string>); V(std::is_polymorphic_v<std::error_category>);
    V(std::is_nothrow_default_constructible_v<std::string>); V(std::is_nothrow_default_constructible_v<std::vector<int>>);
    V(std::is_nothrow_default_constructible_v<std::deque<int>>); V(std::is_nothrow_default_constructible_v<std::list<int>>);
    V(std::is_nothrow_default_constructible_v<MapII>); V(std::is_nothrow_default_constructible_v<UMapII>); V(std::is_nothrow_default_constructible_v<FnV>);
    V(std::is_nothrow_default_constructible_v<std::regex>); V(std::is_nothrow_default_constructible_v<std::locale>);
    V(std::is_nothrow_move_constructible_v<std::string>); V(std::is_nothrow_move_constructible_v<std::vector<int>>);
    V(std::is_nothrow_move_constructible_v<std::deque<int>>); V(std::is_nothrow_move_constructible_v<std::list<int>>);
    V(std::is_nothrow_move_constructible_v<MapII>); V(std::is_nothrow_move_constructible_v<UMapII>); V(std::is_nothrow_move_constructible_v<FnV>);
    V(std::is_nothrow_move_constructible_v<std::any>); V(std::is_nothrow_move_constructible_v<std::stringstream>); V(std::is_nothrow_move_constructible_v<std::regex>);
    V(std::is_nothrow_move_assignable_v<std::string>); V(std::is_nothrow_move_assignable_v<std::vector<int>>); V(std::is_nothrow_move_assignable_v<std::deque<int>>);
    V(std::is_nothrow_move_assignable_v<FnV>); V(std::is_nothrow_swappable_v<std::string>); V(std::is_nothrow_swappable_v<std::deque<int>>);
    V(std::is_nothrow_copy_constructible_v<std::exception_ptr>); V(std::is_nothrow_copy_constructible_v<std::shared_ptr<int>>);
    V(std::is_nothrow_constructible_v<std::string, const char*>); V(std::is_nothrow_constructible_v<std::string_view, const char*>);
    V(std::is_nothrow_constructible_v<std::vector<int>, std::initializer_list<int>>); V(std::is_nothrow_invocable_v<std::less<int>, int, int>);
    V(std::is_nothrow_invocable_v<std::hash<int>, int>); V(std::is_nothrow_invocable_v<std::hash<std::string>, std::string>);
    V(std::is_constructible_v<std::string, std::nullptr_t>); V(std::is_convertible_v<std::string, std::string_view>);
    V(std::is_constructible_v<std::string_view, std::nullptr_t>); V(std::is_convertible_v<const char*, std::string>);
    V(std::is_constructible_v<std::span<int>, std::vector<int>&>); V(std::is_default_constructible_v<std::span<int, 3>>);

    std::string s; std::string_view sv; std::vector<int> v; std::array<int, 3> a {}; std::optional<int> o; std::unique_ptr<int> u; std::shared_ptr<int> sp;
    std::deque<int> d; std::list<int> l; MapII m; UMapII um; FnV fn; std::span<int> spn; VarIC var; std::any an; Tup<int, char> tp; std::atomic<int> at;
    int i = 0; (void)i;
    NX(sv.find('a')); NX(sv.compare(sv)); NX(sv.size()); NX(sv.substr(0)); NX(sv.front()); NX(sv[0]); NX(sv.at(0)); NX(sv.starts_with('a')); NX(sv.remove_prefix(0));
    NX(sv.data()); NX(sv.begin()); NX(sv == sv); NX(sv < sv); NX(sv <=> sv); NX(s.size()); NX(s.capacity()); NX(s.empty()); NX(s.clear()); NX(s[0]); NX(s.front());
    NX(s.back()); NX(s.c_str()); NX(s.data()); NX(s.find('a')); NX(s.compare(s)); NX(s == s); NX(s == "a"); NX(s.begin()); NX(s.swap(s)); NX(s.pop_back());
    NX(s.shrink_to_fit()); NX(s.push_back('a')); NX(s.reserve(1)); NX(s.max_size()); NX(s.starts_with('a')); NX(std::string()); NX(std::string(std::move(s)));
    NX(s = std::move(s)); NX(v.size()); NX(v.empty()); NX(v[0]); NX(v.front()); NX(v.back()); NX(v.data()); NX(v.clear()); NX(v.begin()); NX(v.pop_back());
    NX(v.swap(v)); NX(v.capacity()); NX(v.push_back(1)); NX(v.max_size()); NX(std::vector<int>()); NX(std::vector<int>(std::move(v))); NX(v = std::move(v));
    NX(v == v); NX(a.size()); NX(a[0]); NX(a.front()); NX(a.back()); NX(a.data()); NX(a.begin()); NX(a.fill(0)); NX(a.swap(a)); NX(a.at(0)); NX(a == a);
    NX(std::get<0>(a)); NX(o.has_value()); NX(*o); NX(o.value()); NX(o.reset()); NX(o.value_or(1)); NX(o = 1); NX(o == o); NX(o.emplace(1)); NX(std::optional<int>(1));
    NX(u.get()); NX(*u); NX(u.reset()); NX(u.release()); NX(u == nullptr); NX(std::make_unique<int>(1)); NX(sp.get()); NX(*sp); NX(sp.use_count()); NX(sp.reset());
    NX(d.size()); NX(d.front()); NX(d[0]); NX(d.clear()); NX(d.pop_front()); NX(std::deque<int>()); NX(l.size()); NX(l.front()); NX(l.clear()); NX(l.pop_front());
    NX(std::list<int>()); NX(m.size()); NX(m.clear()); NX(m.begin()); NX(m.find(1)); NX(m[1]); NX(MapII()); NX(um.size()); NX(um.clear()); NX(um.find(1)); NX(UMapII());
    NX(fn()); NX(FnV()); NX(fn = nullptr); NX((bool)fn); NX(spn.size()); NX(spn[0]); NX(spn.front()); NX(spn.data()); NX(spn.subspan(0)); NX(spn.first(0));
    NX(var.index()); NX(std::get<0>(var)); NX(std::get_if<0>(&var)); NX(std::holds_alternative<int>(var)); NX(var = 1); NX(an.has_value()); NX(an.reset()); NX(an.type());
    NX(std::get<0>(tp)); NX(tp == tp); NX(std::make_pair(1, 2)); NX(std::make_tuple(1, 2)); NX(std::tie(i, i)); NX(std::swap(i, i)); NX(std::swap(s, s)); NX(std::swap(v, v));
    NX(std::move(s)); NX(std::forward<int>(i)); NX(std::addressof(i)); NX(std::as_const(i)); NX(std::exchange(i, 1)); NX(std::min(1, 2)); NX(std::max(1, 2));
    NX(std::clamp(1, 0, 2)); NX(std::abs(1)); NX(std::gcd(1, 2)); NX(std::midpoint(1, 2)); NX(std::popcount(1U)); NX(std::bit_cast<int>(1U)); NX(std::to_address(&i));
    NX(std::size(a)); NX(std::data(a)); NX(std::begin(a)); NX(std::end(a)); NX(std::empty(a)); NX(std::ssize(a)); NX(std::size(v)); NX(std::begin(v));
    NX(std::char_traits<char>::length("a")); NX(std::char_traits<char>::compare("a", "a", 1)); NX(std::char_traits<char>::eq('a', 'a'));
    NX(std::hash<int>()(1)); NX(std::hash<std::string>()(s)); NX(std::less<int>()(1, 2)); NX(std::to_string(1)); NX(std::stoi(s)); NX(std::launder(&i));
    NX(at.load()); NX(at.store(1)); NX(at++); NX(at.exchange(1)); NX(std::this_thread::get_id()); NX(std::this_thread::yield()); NX(std::terminate());
    NX(std::current_exception()); NX(std::uncaught_exceptions()); NX(std::chrono::steady_clock::now()); NX(std::numeric_limits<int>::max());
    NX(std::strong_ordering::less < 0); NX(std::is_eq(std::strong_ordering::equal)); NX(std::in_range<int>(1L));
    NX(std::cmp_less(1, 2U)); NX(std::isdigit('a')); NX(std::strlen("a")); NX(std::memcpy(&i, &i, 0)); NX(std::malloc(1)); NX(std::free(nullptr));
    NX(std::abort()); NX(std::exit(0)); NX(std::printf("a")); NX(std::atoi("1")); NX(std::div(1, 1)); NX(std::labs(1L)); NX(std::qsort(nullptr, 0, 0, nullptr));

    TY(unsigned long, std::size_t); TY(long, std::ptrdiff_t); TY(long, std::streamoff); TY(long long, std::streamoff); TY(long, std::streamsize);
    TY(unsigned long, std::string::size_type); TY(long, std::string::difference_type); TY(unsigned long, std::vector<int>::size_type);
    TY(int*, std::array<int, 3>::iterator); TY(const char*, std::string_view::iterator); TY(int*, std::span<int>::iterator); TY(const int*, std::initializer_list<int>::iterator);
    TY(unsigned long, std::array<int, 3>::size_type); TY(long, std::intmax_t); TY(long, std::int64_t); TY(unsigned long, std::uint_fast16_t); TY(signed char, std::int_least8_t);
    TY(::max_align_t, std::max_align_t); TY(decltype(nullptr), std::nullptr_t); TY(long, std::chrono::nanoseconds::rep); TY(long long, std::chrono::nanoseconds::rep);
    TY(std::chrono::nanoseconds, std::chrono::system_clock::duration); TY(std::chrono::microseconds, std::chrono::system_clock::duration);
    TY(long, std::chrono::seconds::rep); TY(long long, std::chrono::seconds::rep); TY(long, std::chrono::hours::rep); TY(int, std::chrono::hours::rep);
    TY(unsigned long, std::thread::native_handle_type); TY(long, std::atomic_ptrdiff_t::value_type); TY(unsigned int, std::wint_t); TY(::fpos_t, std::fpos_t);
    TY(::div_t, std::div_t); TY(::tm, std::tm); TY(::FILE, std::FILE); TY(int, std::sig_atomic_t); TY(long, std::time_t); TY(long, std::clock_t);
    TY(unsigned char, std::underlying_type_t<std::byte>); TY(int, std::underlying_type_t<std::launch>); TY(int, std::underlying_type_t<std::memory_order>);
    TY(int, std::underlying_type_t<std::errc>); TY(int, std::underlying_type_t<std::chars_format>); TY(unsigned long, std::underlying_type_t<std::align_val_t>);
    TY(int, std::underlying_type_t<std::future_errc>); TY(int, std::underlying_type_t<std::cv_status>); TY(int, std::underlying_type_t<std::endian>);
    TY(unsigned long, std::common_type_t<std::size_t, int>); TY(long, std::make_signed_t<std::size_t>); TY(unsigned int, std::make_unsigned_t<wchar_t>);
    TY(signed char, std::make_signed_t<char8_t>); TY(unsigned int, std::make_unsigned_t<char32_t>); TY(long long, std::make_signed_t<unsigned long long>);
    TY(unsigned long, decltype(std::declval<std::string>().size())); TY(long, decltype(std::ssize(std::declval<std::vector<int>&>())));
    TY(long, decltype(std::distance((int*)0, (int*)0))); TY(int, decltype(std::string_view().compare(""))); TY(long, decltype(std::abs(1L)));
    TY(std::ldiv_t, decltype(std::div(1L, 1L))); TY(int, decltype(std::abs((short)1))); TY(int, decltype(std::popcount(1U))); TY(int, decltype(std::bit_width(1U)));
    TY(int, decltype(std::bit_width(1UL))); TY(int, decltype(std::countl_zero(1UL))); TY(int, decltype(std::midpoint(1, 2))); TY(long, decltype(std::gcd(1, 2L)));
    return 0;
}
