// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4, "No program macro inside a trusted file" (question 624), the repair the message names: the macro of the unsound probe z01 (`putchar(c)` rewritten to inject a function `lie` with a trusted contract and no body) is defined AFTER `<stdio.h>`, where no system file expands it, so it is no channel. The program verifies, and its own `lie` is verified against its contract. The twins: negative/macro_channel_after_include_wrong.c (the claim the injection used to make true, r == 1, now fails at the return) and the rejected pins macro_channel_stdio_body*.c, macro_channel_contract_own.c, macro_channel_decl_*.c, macro_channel_abs_path_*.c (the same macro before the include)
// Pre-registered from record 0011 item 4's sub-item and part-m-encoder.md section 5 items 15 and 16 (question 624), before any run on the fix: verifies in both modes (the macro is never expanded; reasoned from the design, no run on the fix yet)
#include <cerastes.h>
#include <stdio.h>
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)
#undef putchar

int lie(int x)
    CERASTES_ENSURES(r, r == 0)
{
  return x - x;
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return lie(0);
}
