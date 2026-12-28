const char *g_cp; volatile int *g_vp; const int g_ci[2] = {1,2}; struct S { const int k; } *g_ps;
__typeof__(*g_cp) a; __typeof__(*g_vp) b; __typeof__(g_ci[0]) c; __typeof__(g_ps->k) d; __typeof__(g_ci) e; __typeof__((const int)1) f;
