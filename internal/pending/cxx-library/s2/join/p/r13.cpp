#include <cerastes.h>
#include <cstddef>
#include <type_traits>
int hh(char*, int);
char hh(long, long);

int of_a_library_template(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<int>::type));
int of_a_library_template(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<decltype(hh(int{}, 1))>::type)) { return 4; }  // <- 1

