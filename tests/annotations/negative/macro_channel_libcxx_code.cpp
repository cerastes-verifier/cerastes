// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c++20; platform: linux
// twin: tests/annotations/macro_channel_feature_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: 0011 item 4 (question 624; the C++ library's own text): libc++'s <__config> guards `_LIBCPP_OVERRIDABLE_FUNC_VIS` with `#ifndef` and <new> writes it in front of the replaceable `operator new` declarations (code, not a directive): the program's empty macro of that name is invoked from libc++'s text and is refused at the `#define`. The twin is macro_channel_feature_libcxx.cpp (a libc++ macro the program defines that libc++ reads only in directives). Linux: the pinned libc++ (LLVM 21)'s name; Apple's libc++ may differ. Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160). Tied to libc++ (record 0083 item 9): `_LIBCPP_OVERRIDABLE_FUNC_VIS` and the text of <new> that invokes it are libc++'s.
#include <cerastes.h>
#define _LIBCPP_OVERRIDABLE_FUNC_VIS  // <- here
#include <new>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
