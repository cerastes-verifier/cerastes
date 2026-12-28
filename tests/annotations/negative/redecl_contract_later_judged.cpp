// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L16
// twin: tests/annotations/contracts/redecl_written_same.c
// Pins: record 0006 item 6 with question 2039: a later contract that names the library is refused, in the same words too: what stood in a template's arguments is not kept (every naming of an instance is one type), and the library's types are libc++'s here.
// The first says `r == 1` for clang++ in its second text (`decltype(hh(int{}, 1))` picks the other `hh`; g++ 15 reads 4, as the front end does), and was verified with the first's 4
#include <cerastes.h>
#include <cstddef>
#include <type_traits>
int hh(char*, int);
char hh(long, long);

int of_a_library_template(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<int>::type));
int of_a_library_template(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<decltype(hh(int{}, 1))>::type)) { return 4; }  // <- 1

int of_a_library_name(int n) CERASTES_ENSURES(r, r == (int)(std::size_t)4);
int of_a_library_name(int n) CERASTES_ENSURES(r, r == (int)(std::size_t)4) { return 4; }  // <- 2
