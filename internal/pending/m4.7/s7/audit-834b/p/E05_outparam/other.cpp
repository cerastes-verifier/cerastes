
int peek(int *(*const **)());
extern "C" int *get() { return ({ int *(*const *z)(); peek(&z); (*z)(); }); }
