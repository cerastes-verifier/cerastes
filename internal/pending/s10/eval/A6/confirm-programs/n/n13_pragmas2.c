#pragma push_macro("FOO")
#pragma pop_macro("FOO")
#pragma pack(1)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack()
#pragma weak foo
#pragma GCC push_options
#pragma GCC pop_options
#pragma GCC target ("sve")
#pragma GCC diagnostic ignored "-Wall"
#pragma GCC system_header
#pragma GCC visibility push(hidden)
#pragma GCC visibility pop
#pragma STDC FP_CONTRACT ON
#pragma STDC FENV_ACCESS ON
#pragma STDC CX_LIMITED_RANGE ON
#pragma STDC FENV_ROUND FE_DOWNWARD
#pragma redefine_extname foo bar
#pragma once
int main(void) { return 0; }
