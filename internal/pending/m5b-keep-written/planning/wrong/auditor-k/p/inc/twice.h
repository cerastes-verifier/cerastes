#ifdef SECOND
static inline int ht(int n) { return __builtin_constant_p(n) ? n : n; }
#endif
