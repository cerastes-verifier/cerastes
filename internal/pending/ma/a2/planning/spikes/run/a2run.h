// what cerastes_run.h would gain (a spike of A2's planning): prefix forms that keep the asm statement as their substatement
#define CERASTES_ASM_REQUIRES(...) \
    for (bool cerastes_asm_r_ = ([&]() { contract_assert(CERASTES_CLAUSE_(__VA_ARGS__)); }(), true); cerastes_asm_r_; cerastes_asm_r_ = false)
#if CERASTES_RUN_CONTRACTS == 2
#define CERASTES_ASM_ENSURES(...) \
    for (bool cerastes_asm_e_ = true; cerastes_asm_e_; cerastes_asm_e_ = false, [&]() { contract_assert(CERASTES_CLAUSE_(__VA_ARGS__)); }())
#else
#define CERASTES_ASM_ENSURES(...)
#endif
