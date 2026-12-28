// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L37
// twin: tests/scalar/library_traits_libstdcxx.cpp
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0006 item 6 with question 2039, tied to libstdc++: there the front end resolves these traits' `::type` itself and leaves a typeref that looks like the program's (position the use, scope the file's), and a later contract that names one was accepted;
// it is a name of the library and is refused. The front end reads 4 (`decltype(hh(int{}, 1))` is `int` for it, `int{}` a null pointer, as g++ 15 reads it) and clang++ reads 1 (`char`), so for a clang++ build each later contract is one that its function does not satisfy. `remove_const_t` is the same trait through an alias. The first declaration names the same trait of `int`, so that the later one names an instance that exists and nothing but the trait is left to refuse (every naming of an instance is one type)
#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);

int of_remove_const(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<int>::type));
int of_remove_const(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<decltype(hh(int{}, 1))>::type)) { return 4; }  // <- 1

int of_remove_cv(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_cv<int>::type));
int of_remove_cv(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_cv<decltype(hh(int{}, 1))>::type)) { return 4; }  // <- 2

int of_remove_volatile(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_volatile<int>::type));
int of_remove_volatile(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_volatile<decltype(hh(int{}, 1))>::type)) { return 4; }  // <- 3

int of_remove_reference(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_reference<int>::type));
int of_remove_reference(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_reference<decltype(hh(int{}, 1))>::type)) { return 4; }  // <- 4

int of_remove_cvref(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_cvref<int>::type));
int of_remove_cvref(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_cvref<decltype(hh(int{}, 1))>::type)) { return 4; }  // <- 5

int of_enable_if(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::enable_if<true, int>::type));
int of_enable_if(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::enable_if<true, decltype(hh(int{}, 1))>::type)) { return 4; }  // <- 6

int of_the_alias(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const_t<int>));
int of_the_alias(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const_t<decltype(hh(int{}, 1))>)) { return 4; }  // <- 7
