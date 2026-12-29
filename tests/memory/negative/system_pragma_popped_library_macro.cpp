// expect: rejected cerastes-program_macro_in_system_file @ L5
// twin: tests/memory/system_pragma_macro_operator.c
// Pins: record 0084 C5, Audit P (P1) of M5b keep-written: a macro of libc++'s pragma operator that the program defines and brings back with `pop_macro` after `<__config>` has redefined it. The fork's 0045 gives the restored macro its own position, and record 0011 item 4's gate refuses it before the events' gate is asked. Tied to libc++: libstdc++ has no `<__config>`
// verify-options: --stdlib=libc++
#define _LIBCPP_TOSTRING(x) _LIBCPP_TOSTRING2(x evil)  // <- here
#pragma push_macro("_LIBCPP_TOSTRING")
#include <__config>
#pragma pop_macro("_LIBCPP_TOSTRING")
#include <cerastes.h>
#include <cstddef>

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
