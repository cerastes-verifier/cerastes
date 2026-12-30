#include <cerastes.h>
#include <string>
#include <utility>
#include <tuple>
#include <algorithm>
struct P { int i; char c; };
struct Q { [[no_unique_address]] P p; char d; };
struct E {};
struct NE { [[no_unique_address]] E e; };
struct NE2 { [[no_unique_address]] E e; [[no_unique_address]] E f; };
static_assert((long long)sizeof(std::string) == 24, "");
static_assert((long long)alignof(std::string) == 8, "");
static_assert((long long)sizeof(std::pair<int, char>) == 8, "");
static_assert((long long)alignof(std::pair<int, char>) == 4, "");
static_assert((long long)sizeof(std::pair<Q, char>) == 16, "");
static_assert((long long)alignof(std::pair<Q, char>) == 4, "");
static_assert((long long)sizeof(std::pair<P, char>) == 12, "");
static_assert((long long)alignof(std::pair<P, char>) == 4, "");
static_assert((long long)sizeof(std::ranges::in_found_result<P>) == 12, "");
static_assert((long long)alignof(std::ranges::in_found_result<P>) == 4, "");
static_assert((long long)sizeof(std::ranges::in_found_result<P*>) == 16, "");
static_assert((long long)alignof(std::ranges::in_found_result<P*>) == 8, "");
static_assert((long long)sizeof(std::ranges::in_in_result<P, char>) == 12, "");
static_assert((long long)alignof(std::ranges::in_in_result<P, char>) == 4, "");
static_assert((long long)sizeof(std::ranges::min_max_result<P>) == 16, "");
static_assert((long long)alignof(std::ranges::min_max_result<P>) == 4, "");
static_assert((long long)sizeof(std::tuple<NE, char>) == 1, "");
static_assert((long long)alignof(std::tuple<NE, char>) == 1, "");
static_assert((long long)sizeof(std::tuple<E, char>) == 1, "");
static_assert((long long)alignof(std::tuple<E, char>) == 1, "");
static_assert((long long)sizeof(std::tuple<E, E>) == 2, "");
static_assert((long long)alignof(std::tuple<E, E>) == 1, "");
static_assert((long long)sizeof(std::tuple<E, E, E, char>) == 3, "");
static_assert((long long)alignof(std::tuple<E, E, E, char>) == 1, "");
static_assert((long long)sizeof(std::pair<E, E>) == 2, "");
static_assert((long long)alignof(std::pair<E, E>) == 1, "");
static_assert((long long)sizeof(std::tuple<NE2, char>) == 2, "");
static_assert((long long)alignof(std::tuple<NE2, char>) == 1, "");
static_assert((long long)sizeof(std::ranges::in_in_result<E, E>) == 2, "");
static_assert((long long)alignof(std::ranges::in_in_result<E, E>) == 1, "");
static_assert((long long)sizeof(std::ranges::in_in_result<NE2, E>) == 3, "");
static_assert((long long)alignof(std::ranges::in_in_result<NE2, E>) == 1, "");
static_assert((long long)(__is_empty(NE)) == 1, "");
static_assert((long long)(__is_empty(NE2)) == 1, "");
