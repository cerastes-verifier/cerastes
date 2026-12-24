
struct M {}; int *peek(M);
extern "C" int *get() { return peek(M{}); }
