import sys
P=sys.argv[1]
H='''#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>
#include <cerastes.h>
'''
F='int f(int n) CERASTES_REQUIRES(n >= 0 && n <= 10) CERASTES_ENSURES(r, r == n)\n{\n%s    return n;\n}\n'
T=[ # declarations, body
('using S0 = std::map<std::string, std::vector<int>>;',''),
('using S0 = std::unordered_map<std::uint32_t, std::pair<const char*, std::size_t>>;',''),
('using CB = std::function<void(int, const char*)>;',''),
('using CB = std::function<int(int count, const char* name)>;',''),
('typedef std::function<bool(const std::string&, unsigned long)> pred_t;',''),
('struct data { int v; }; using V = std::vector<data>;',''),
('struct size { int w; int h; }; using V = std::vector<size>;',''),
('struct value { int v; }; using V = std::optional<value>;',''),
('struct node { int key; node* next; }; using V = std::map<int, node*>;',''),
('struct count { int c; }; using V = std::vector<count>;',''),
('struct begin { int c; }; using V = std::vector<begin>;',''),
('struct max { int c; }; using V = std::vector<max>;',''),
('struct token { int k; }; using H = std::function<token(int)>; using G = std::function<int(token)>;',''),
('struct range { int lo; int hi; }; using V = std::vector<range>; using F2 = std::function<int(range)>;',''),
('struct move { int x; int y; }; using V = std::vector<move>; using F2 = std::function<int(const move&)>;',''),
('struct swap { int a; }; using F2 = std::function<int(swap)>;',''),
('struct plus { int a; }; using V = std::vector<plus>;',''),
('struct filter { int a; }; using F2 = std::function<filter(filter*)>;',''),
('enum class color { red, green }; using V = std::map<color, std::string>;',''),
('enum kind { k_a, k_b }; using V = std::vector<kind>;',''),
('using V = std::vector<std::unique_ptr<int>>; using W = std::vector<std::shared_ptr<const char>>;',''),
('using D = std::unique_ptr<FILE, int (*)(FILE*)>;',''),
('using V = std::variant<int, double, std::string>; using T3 = std::tuple<int, char, long long>;',''),
('using A = std::array<unsigned char, 16>; using B = std::array<std::array<int, 3>, 3>;',''),
('using M = std::map<int, int>::iterator; using K = std::vector<int>::size_type; using Q = std::pair<M, K>;',''),
('using M = std::chrono::duration<long, std::ratio<1, 1000>>;',''),
('using M = std::chrono::time_point<std::chrono::steady_clock, std::chrono::nanoseconds>;',''),
('namespace app { struct item { int v; }; namespace detail { typedef item alias; } } using V = std::vector<app::detail::alias>;',''),
('typedef int row[4]; using V = std::vector<row*>; using W = std::unique_ptr<int[]>;',''),
('struct P { int x; int m; }; using V = std::map<int P::*, const char*>;',''),
('','    static_assert(sizeof(std::vector<int>) >= sizeof(void*));\n    static_assert(std::is_same_v<std::common_type_t<int, long>, long>);\n'),
('','    int list = 3; int pair = 4; if (list < n && n > pair) { n = n + 0; }\n'),
('','    int count = 3; int size = 4; if (count < n && n > size) { n = n + 0; }\n'),
('','    int duration = 3; int range = 4; if (duration < 10 && n > 0) { n = n + 0; } if (range < n || n > 2) { n = n + 0; }\n'),
('','    int max = std::numeric_limits<int>::max(); if (n < max) { n = n + 0; }\n'),
('','    int i = 0; while (i < n) CERASTES_INVARIANT(0 <= i && i <= n) { i = i + 1; }\n'),
('','    unsigned long s = sizeof(std::pair<int, char>); n = n + (int)(s - s);\n'),
('','    unsigned long s = sizeof(std::array<int, 4>); n = n + (int)(s - s);\n'),
('struct pt { int x; int y; };','    unsigned long s = sizeof(std::pair<pt, struct pt*>) + sizeof(std::optional<pt>); n = n + (int)(s - s);\n'),
('using I = std::conditional_t<true, int, long>; using J = std::remove_cv_t<const volatile int>;','    I i = n; J j = i; n = j;\n'),
('using I = std::conditional_t<sizeof(void*) == 8, long, int>;',''),
('using A = std::array<char, 4 * 4>;',''),
('constexpr int N = 8; using A = std::array<char, N>;',''),
('struct error { int code; }; struct time { int s; }; struct id { int v; }; using V = std::map<id, std::pair<error, struct time>>;',''),
('struct string_view { const char* p; }; using V = std::vector<string_view>;',''),
('using V = std::vector<std::byte>; using U = std::vector<std::uint8_t>; using Z = std::vector<size_t>; using Y = std::vector<uint64_t>;',''),
('using C = std::less<>; using M = std::map<std::string, int, std::less<>>; using N2 = std::greater<int>;',''),
('using F3 = std::function<void()>; using F4 = std::vector<std::function<void (int) >>; using F5 = std::function<void(int (*)(int), ...)>;',''),
('using F3 = std::function<int(int argc, char** argv)>; using F4 = std::function<void(int (*cb)(int))>; using F5 = std::function<void(const char* const s[])>;',''),
('using F3 = std::function<void(int xs[3])>;',''),
('using V = std::vector<long unsigned int>; using W = std::pair<signed char, unsigned long long int>;',''),
]
for i,(d,b) in enumerate(T):
    for v in ('q','u'):
        dd,bb=d,b
        u=''
        if v=='u':
            u='using namespace std;\n'
        open(f'{P}/{v}{i:02d}.cpp','w').write(H+u+dd+'\n'+F%bb)
print(len(T))
