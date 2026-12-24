#pragma GCC system_header
static inline int *leak0(void) { return pick(); }
int *leak(void) { return leak0(); }
