// expect: rejected cerastes-call_without_contract @ L13
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/cstdlib_libstdcxx.cpp
// Pins: 0083 item 4 (a): a program that defines VLIBC_CSTDLIB still reads the library's <cstdlib> (std::free is declared) and loses only the contracts
// Pre-registered from record 0083 "Tests" item 4, before any run of this file: call_without_contract at the program's own call
#define VLIBC_CSTDLIB
#include <cstdlib>
#include <cerastes.h>

void f()
{
  std::free(nullptr);  // <- here
}
