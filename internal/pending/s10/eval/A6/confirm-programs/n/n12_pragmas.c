#pragma push_macro("FOO")
#pragma pop_macro("FOO")
#pragma pack(1)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack()
#pragma weak foo
#pragma weak foo = bar
#pragma GCC optimize ("O3")
#pragma GCC optimize ("fast-math")
#pragma GCC optimize ("wrapv")
#pragma GCC push_options
#pragma GCC pop_options
#pragma GCC target ("sve")
#pragma GCC diagnostic ignored "-Wall"
#pragma GCC poison BAR
#pragma GCC system_header
#pragma GCC visibility push(hidden)
#pragma GCC visibility pop
#pragma GCC ivdep
#pragma GCC unroll 4
#pragma clang optimize off
#pragma clang fp contract(fast)
#pragma clang attribute push(__attribute__((aligned(16))), apply_to = variable)
#pragma clang attribute pop
#pragma clang diagnostic push
#pragma clang diagnostic pop
#pragma clang assume_nonnull begin
#pragma clang assume_nonnull end
#pragma clang section bss = "x"
#pragma STDC FP_CONTRACT ON
#pragma STDC FP_CONTRACT OFF
#pragma STDC FENV_ACCESS ON
#pragma STDC FENV_ACCESS OFF
#pragma STDC CX_LIMITED_RANGE ON
#pragma STDC FENV_ROUND FE_DOWNWARD
#pragma STDC FENV_DEC_ROUND FE_DEC_DOWNWARD
#pragma redefine_extname foo bar
#pragma scalar_storage_order big-endian
#pragma scalar_storage_order default
#pragma ms_struct on
#pragma ms_struct off
#pragma options align=packed
#pragma options align=reset
#pragma align 16 (baz)
#pragma unused(x)
#pragma mark - section
#pragma once
#pragma omp parallel
#pragma region x
#pragma endregion
#pragma message("x")
#pragma warning(disable: 4996)
#pragma comment(lib, "x")
#pragma unknown_thing
#pragma clang fp reassociate(on)
#pragma float_control(precise, off)
#pragma EDG xx
#pragma diag_suppress 1
#pragma instantiate x
#pragma stdc FP_CONTRACT ON
#pragma cerastes x
int main(void) { return 0; }
