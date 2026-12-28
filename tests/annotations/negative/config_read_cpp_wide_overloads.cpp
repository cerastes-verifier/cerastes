// expect: rejected cerastes-config_macro_read @ L12
// expect: rejected cerastes-config_macro_read @ L13
// expect: rejected cerastes-config_macro_read @ L14
// expect: rejected cerastes-config_macro_read @ L15
// expect: rejected cerastes-config_macro_read @ L16
// mode: c++20
// twin: tests/annotations/config_read_c_wide_overloads.c
// Pins: record 0011's amendment of 2026-12-28, item (5) (Audit W1, finding 1): the five functions whose overloads glibc gives g++ alone, `wcschr`, `wcsrchr`, `wcspbrk`, `wcsstr` and `wmemchr`, are refused as names in a C++ program, one line each, so that a shortened list is seen. Under libstdc++ g++ returns `const wchar_t*` from a `const wchar_t*` and the front end `wchar_t*`.
// Pre-registered from the record, before edg-backend-B's rule was in the binary.
#include <string>
#include <cerastes.h>
decltype(std::wcschr((const wchar_t*)nullptr, L'a')) a = nullptr;  // <- here
decltype(std::wcsrchr((const wchar_t*)nullptr, L'a')) b = nullptr;  // <- here
decltype(std::wcspbrk((const wchar_t*)nullptr, L"a")) c = nullptr;  // <- here
decltype(std::wcsstr((const wchar_t*)nullptr, L"a")) d = nullptr;  // <- here
decltype(std::wmemchr((const wchar_t*)nullptr, L'a', 1)) e = nullptr;  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
