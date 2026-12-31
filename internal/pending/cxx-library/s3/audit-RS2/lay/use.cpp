#include <algorithm>
#include <functional>
#include <tuple>
#include <optional>
#include <variant>
#include <memory>
#include <ranges>
#include <list>
#include <forward_list>
#include <map>
#include <set>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <atomic>
#include <future>
#include <unordered_map>
#include <unordered_set>
#include <any>
#include <memory_resource>
#include <scoped_allocator>
#include <sstream>
#include <fstream>
#include <regex>
#include <filesystem>
#include <thread>
#include <condition_variable>
#include <shared_mutex>
#include <semaphore>
#include <barrier>
#include <latch>
#include <valarray>
#include <random>
#include <system_error>
#include <iterator>
#include <numeric>
#include <coroutine>
#include <span>
#include <charconv>
#include <compare>
#include <typeindex>
#include <locale>
template<class T> void one(T a, T b) {
    std::list<T> l{a, b}; l.sort([](const T&, const T&) { return false; }); std::forward_list<T> fl{a}; fl.push_front(b);
    std::map<int, T> m; m.emplace(1, a); auto nh = m.extract(m.begin()); m.insert(std::move(nh)); std::multimap<int, T> mm; mm.emplace(1, a);
    std::unordered_map<int, T> um; um.emplace(1, a); um[1]; auto un = um.extract(um.begin()); um.insert(std::move(un)); std::unordered_multimap<std::string, T> umm; umm.emplace("a", a);
    std::vector<T> v{a, b}; v.push_back(a); v.insert(v.begin(), a); std::deque<T> d{a}; d.push_back(b); std::queue<T> q; q.push(a); std::stack<T> st; st.push(a);
    auto sp = std::make_shared<T>(a); std::weak_ptr<T> wp = sp; std::shared_ptr<T> s2(new T(a)); std::shared_ptr<T> s3(new T(a), [](T* p) { delete p; }); auto s4 = std::allocate_shared<T>(std::pmr::polymorphic_allocator<T>{}, a); std::shared_ptr<T> s5(new T(a), std::default_delete<T>{}, std::allocator<T>{});
    std::optional<T> o{a}; o = b; std::variant<int, T, std::string> va{a}; std::visit([](auto&) {}, va); std::tuple<T, int, char> t{a, 1, 'a'}; std::any an = a; (void)std::any_cast<T>(an);
    std::promise<T> p; auto f = p.get_future(); p.set_value(a); auto sf = f.share(); std::packaged_task<T(T)> pt([](T x) { return x; }); pt(a); auto as = std::async(std::launch::async, [a] { return a; }); as.get(); auto as2 = std::async(std::launch::deferred, [a] { return a; }); as2.get();
    std::function<T(T)> fn = [a](T x) { return a; }; fn(a); auto bn = std::bind([](T, int) {}, a, std::placeholders::_1); bn(1); auto bf = std::bind_front([](T, int) {}, a); bf(1); auto nf = std::not_fn([](T) { return false; }); (void)nf(a);
    std::vector<std::vector<T>> vv{{a}}; for (auto&& x : vv | std::views::join) (void)x; for (auto&& x : v | std::views::filter([](const T&) { return true; }) | std::views::transform([](const T& y) { return y; }) | std::views::take(3) | std::views::drop(1)) (void)x;
    for (auto&& x : v | std::views::take_while([](const T&) { return true; }) | std::views::common) (void)x; for (auto&& x : v | std::views::drop_while([](const T&) { return true; }) | std::views::reverse) (void)x;
    for (auto&& x : std::views::single(a)) (void)x; for (auto&& x : std::views::counted(v.data(), 2)) (void)x; for (auto&& x : v | std::views::split(a)) (void)x;
    std::ranges::copy(v, std::back_inserter(d)); std::ranges::for_each(v, [](T&) {}); std::ranges::min_max_result<T> mr{a, b}; (void)mr;
    std::pmr::vector<T> pv; pv.push_back(a); std::scoped_allocator_adaptor<std::pmr::polymorphic_allocator<T>> sa; std::vector<T, decltype(sa)> sv; sv.push_back(a);
    std::istringstream is; std::ranges::istream_view<int> iv(is); for (int x : iv) (void)x;
}
struct S3 { int i; char c; bool operator==(const S3&) const = default; };
struct S1 { char c; bool operator==(const S1&) const = default; };
int main() {
    one<S3>({1, 'a'}, {2, 'b'}); one<S1>({'a'}, {'b'}); one<std::string>("a", "b"); one<std::pair<int, char>>({1, 'a'}, {2, 'b'}); one<std::optional<char>>('a', 'b'); one<std::tuple<std::less<>, char>>({}, {});
    std::regex r("a(b)*c"); std::smatch m; std::string s("abc"); std::regex_search(s, m, r); std::sregex_iterator it(s.begin(), s.end(), r); std::sregex_token_iterator ti(s.begin(), s.end(), r); std::regex_replace(s, r, "x");
    std::thread th([] {}); th.join(); std::jthread jt([](std::stop_token) {}); std::stop_source ss; std::stop_callback cb(ss.get_token(), [] {}); std::condition_variable_any cv; std::shared_mutex sm; std::shared_lock sl(sm); std::unique_lock ul(sm, std::defer_lock);
    std::barrier ba(1, []() noexcept {}); std::latch la(1); std::counting_semaphore<4> cs(1); std::filesystem::path p("/a"); for (auto& e : std::filesystem::recursive_directory_iterator(p)) (void)e;
    std::valarray<int> v{1, 2}; v = v + v * 2; v[std::slice(0, 1, 1)] = v[std::slice(0, 1, 1)]; std::mt19937 g; std::uniform_int_distribution<> ud; ud(g); std::normal_distribution<> nd; nd(g); std::discrete_distribution<> dd{1, 2}; dd(g); std::piecewise_linear_distribution<> pl; pl(g);
    std::pmr::synchronized_pool_resource pr; std::pmr::monotonic_buffer_resource mb; std::ofstream of;
}
