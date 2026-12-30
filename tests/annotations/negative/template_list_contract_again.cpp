// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L25
// mode: c++20; platform: linux
// twin: tests/annotations/template_list_contracts.cpp
// Pins: record 0084 C9 (v) (question 2039): the walk of a contract written again reads the declared type of a parameter, whose outermost `const` the front end takes off with the name of the trait that gave it. The first pair writes the same trait twice (`main` verified it); the second is the program whose two contracts differ by a `decltype` inside the trait.
#include <cerastes.h>
#include <type_traits>

using CI = const int;

int pick(int (*p)(CI));

int same(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(std::add_const<int>::type))nullptr))));
int same(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(std::add_const<int>::type))nullptr)))) { return 4; }  // <- here

int hh(char*, int);
char hh(long, long);

using CC = const char;

char pick(int (*p)(CC));

int differs(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(std::add_const<int>::type))nullptr))));

int differs(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(std::add_const<decltype(hh(int{}, 1))>::type))nullptr)))) { return 4; }  // <- here
