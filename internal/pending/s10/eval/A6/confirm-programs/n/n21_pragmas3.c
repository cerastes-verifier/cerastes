#pragma push_macro("FOO")
#pragma pop_macro("FOO")
#pragma GCC push_options
#pragma GCC pop_options
#pragma GCC target ("sve")
#pragma GCC diagnostic ignored "-Wall"
#pragma GCC visibility push(hidden)
#pragma GCC visibility pop
#pragma STDC FP_CONTRACT ON
#pragma STDC FENV_ACCESS ON
#pragma STDC CX_LIMITED_RANGE ON
#pragma STDC FENV_ROUND FE_DOWNWARD
#pragma once
int main(void) { return 0; }
